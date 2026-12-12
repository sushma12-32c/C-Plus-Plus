#!/usr/bin/env python3
"""Build the repository example and run focused showArray checks."""

from pathlib import Path
import subprocess
import sys
import os
import shutil


ROOT = Path(__file__).resolve().parents[2]
TASK_DIR = Path(__file__).resolve().parent
BUILD_DIR = TASK_DIR / "build"
ENV = os.environ.copy()
LOCAL_CMAKE_BIN = ROOT / "work" / "tools" / "bin"
if LOCAL_CMAKE_BIN.is_dir():
    ENV["PATH"] = str(LOCAL_CMAKE_BIN) + os.pathsep + ENV.get("PATH", "")
    ENV["PYTHONPATH"] = str(ROOT / "work" / "tools") + os.pathsep + ENV.get("PYTHONPATH", "")


def run(command):
    print("$ {}".format(" ".join(str(part) for part in command)), flush=True)
    subprocess.run(command, cwd=ROOT, check=True, env=ENV)


def executable(path):
    return path.with_suffix(".exe") if sys.platform == "win32" else path


def main():
    repository_build = BUILD_DIR / "repository"
    check_build = BUILD_DIR / "check"

    if shutil.which("cmake", path=ENV.get("PATH")) is None:
        compiler = shutil.which(ENV.get("CXX", ""), path=ENV.get("PATH"))
        if compiler is None:
            compiler = next(
                (shutil.which(name, path=ENV.get("PATH"))
                 for name in ("clang++", "c++", "g++")
                 if shutil.which(name, path=ENV.get("PATH")) is not None),
                None,
            )
        if compiler is None and Path("/usr/bin/clang++").exists():
            compiler = "/usr/bin/clang++"
        if compiler is None:
            raise RuntimeError("CMake and a C++ compiler are both required")

        repository_build.mkdir(parents=True, exist_ok=True)
        check_build.mkdir(parents=True, exist_ok=True)
        flags = ["-std=c++14", "-Wall", "-Wextra", "-Wno-register", "-Werror=vla"]
        repository_executable = executable(repository_build / "random_pivot_quick_sort")
        check_executable = executable(check_build / "show_array_check")
        run([compiler, *flags, str(ROOT / "sorting" / "random_pivot_quick_sort.cpp"), "-o", str(repository_executable)])
        run([str(repository_executable)])
        run([compiler, *flags, str(TASK_DIR / "check.cpp"), "-o", str(check_executable)])
        run([str(check_executable)])
        return

    run(["cmake", "-S", str(ROOT), "-B", str(repository_build), "-DUSE_OPENMP=OFF"])
    run(["cmake", "--build", str(repository_build), "--target", "random_pivot_quick_sort"])
    run([str(executable(repository_build / "sorting" / "random_pivot_quick_sort"))])

    run(["cmake", "-S", str(TASK_DIR), "-B", str(check_build)])
    run(["cmake", "--build", str(check_build), "--target", "show_array_check"])
    run([str(executable(check_build / "show_array_check"))])


if __name__ == "__main__":
    main()
