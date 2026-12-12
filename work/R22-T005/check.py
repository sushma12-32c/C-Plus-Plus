#!/usr/bin/env python3
"""Build and run deterministic generate_samples regression checks."""

from pathlib import Path
import os
import shutil
import subprocess


ROOT = Path(__file__).resolve().parents[2]
TASK_DIR = ROOT / "work" / "R22-T005"
BUILD_DIR = TASK_DIR / "build"


def run(command):
    print("$ {}".format(" ".join(str(part) for part in command)), flush=True)
    environment = os.environ.copy()
    local_packages = ROOT / "work" / "tools"
    if local_packages.exists():
        environment["PYTHONPATH"] = str(local_packages) + os.pathsep + environment.get("PYTHONPATH", "")
    subprocess.run(command, cwd=ROOT, check=True, env=environment)


def main():
    cmake = shutil.which("cmake")
    if not cmake and (ROOT / "work" / "tools" / "bin" / "cmake").exists():
        cmake = str(ROOT / "work" / "tools" / "bin" / "cmake")
    if not cmake:
        compiler = shutil.which(os.environ.get("CXX", ""))
        if compiler is None:
            compiler = next(
                (shutil.which(name) for name in ("clang++", "c++", "g++")
                 if shutil.which(name) is not None),
                None,
            )
        if compiler is None and Path("/usr/bin/clang++").exists():
            compiler = "/usr/bin/clang++"
        if compiler is None:
            raise RuntimeError("CMake and a C++ compiler are both required")
        BUILD_DIR.mkdir(parents=True, exist_ok=True)
        executable = BUILD_DIR / "generate_samples_test"
        run([compiler, "-std=c++17", "-Wall", "-Wextra", "-Wno-register",
             "-Werror=vla", "-DINTEGRAL_APPROXIMATION2_TEST",
             str(TASK_DIR / "test.cpp"), "-o", str(executable)])
        run([str(executable)])
        return
    run([cmake, "-S", str(TASK_DIR), "-B", str(BUILD_DIR)])
    run([cmake, "--build", str(BUILD_DIR), "--target", "generate_samples_test"])
    executable = BUILD_DIR / "generate_samples_test"
    run([str(executable)])


if __name__ == "__main__":
    main()
