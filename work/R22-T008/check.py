#!/usr/bin/env python3
"""Build and verify the MinHeap empty-result and ordinary-input examples."""

from pathlib import Path
import os
import shutil
import subprocess
import sys


ROOT = Path(__file__).resolve().parents[2]
TASK_DIR = ROOT / "work" / "R22-T008"
BUILD_DIR = TASK_DIR / "build"
EXPECTED_OUTPUT = (
    "Empty extractMin returned INT_MAX\n"
    "Ordinary extracts: 1 2 3\n"
    "2 4 1"
)


def run(command, capture_output=False):
    print("$ {}".format(" ".join(str(part) for part in command)), flush=True)
    environment = os.environ.copy()
    local_packages = ROOT / "work" / "tools"
    if local_packages.exists():
        environment["PYTHONPATH"] = str(local_packages) + os.pathsep + environment.get("PYTHONPATH", "")
    return subprocess.run(
        command,
        cwd=ROOT,
        check=True,
        env=environment,
        capture_output=capture_output,
        text=True,
    )


def main():
    cmake = shutil.which("cmake")
    if not cmake:
        cmake = str(ROOT / "work" / "tools" / "bin" / "cmake")
    run([cmake, "-S", str(TASK_DIR), "-B", str(BUILD_DIR)])
    run([cmake, "--build", str(BUILD_DIR), "--target", "binaryheap"])

    executable = BUILD_DIR / "binaryheap"
    if sys.platform == "win32":
        executable = executable.with_suffix(".exe")
    result = run([str(executable)], capture_output=True)
    print(result.stdout, end="", flush=True)
    if result.stdout != EXPECTED_OUTPUT:
        raise SystemExit(
            "binaryheap output mismatch: expected {!r}, got {!r}".format(
                EXPECTED_OUTPUT, result.stdout
            )
        )
    if result.stderr:
        print(result.stderr, file=sys.stderr, end="", flush=True)


if __name__ == "__main__":
    main()
