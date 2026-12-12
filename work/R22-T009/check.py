#!/usr/bin/env python3
"""Build, run assertions, and validate the LCS scaling report format."""

from pathlib import Path
import os
import re
import shutil
import subprocess
import sys


ROOT = Path(__file__).resolve().parents[2]
TASK_DIR = ROOT / "work" / "R22-T009"
BUILD_DIR = TASK_DIR / "build"
SIZES = [256, 512, 1024]
SCALING_ROW = re.compile(
    r"^Scaling n=(\d+), repetitions=(\d+), result=(\d+), "
    r"median_us=([0-9]+\.[0-9]+), range_us=([0-9]+\.[0-9]+)\.\.([0-9]+\.[0-9]+)$"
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
    run(
        [
            cmake,
            "-S",
            str(TASK_DIR),
            "-B",
            str(BUILD_DIR),
            "-DCMAKE_BUILD_TYPE=Debug",
        ]
    )
    run(
        [
            cmake,
            "--build",
            str(BUILD_DIR),
            "--config",
            "Debug",
            "--target",
            "longest_common_string",
        ]
    )

    executable = BUILD_DIR / "longest_common_string"
    if sys.platform == "win32":
        executable = executable.with_suffix(".exe")
    if not executable.exists():
        executable = BUILD_DIR / "Debug" / executable.name
    result = run([str(executable)], capture_output=True)
    print(result.stdout, end="", flush=True)

    lines = result.stdout.splitlines()
    if not lines or lines[0] != "All tests have successfully passed!":
        raise SystemExit("native correctness assertions did not report success")
    rows = [SCALING_ROW.fullmatch(line) for line in lines[1:]]
    if len(rows) != len(SIZES) or any(row is None for row in rows):
        raise SystemExit("expected exactly three well-formed scaling rows")

    for row, expected_size in zip(rows, SIZES):
        size, repetitions, actual, median, minimum, maximum = row.groups()
        median, minimum, maximum = map(float, (median, minimum, maximum))
        if int(size) != expected_size or int(repetitions) != 5 or int(actual) != 0:
            raise SystemExit("scaling row has unexpected input or result: {}".format(row.group()))
        if not (minimum <= median <= maximum):
            raise SystemExit("reported median is outside its observed range")
    if result.stderr:
        print(result.stderr, file=sys.stderr, end="", flush=True)


if __name__ == "__main__":
    main()
