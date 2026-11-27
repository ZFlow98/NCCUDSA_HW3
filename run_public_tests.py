#!/usr/bin/env python3
import os
from pathlib import Path
import subprocess
import sys

HERE = Path(__file__).resolve().parent
compiler = os.environ.get("CXX", "g++")
exe = HERE / ("public_tests.exe" if os.name == "nt" else "public_tests")
try:
    result = subprocess.run([compiler, "-std=c++20", "-O2", "-Wall", "-Wextra", "-pedantic", "public_tests.cpp", "-o", str(exe)], cwd=HERE)
except OSError as exc:
    print(f"Cannot start compiler: {exc}", flush=True)
    sys.exit(2)
if result.returncode:
    sys.exit(1)
try:
    cases = subprocess.check_output([str(exe), "list"], text=True, cwd=HERE).splitlines()
except (OSError, subprocess.CalledProcessError) as exc:
    print(f"Cannot list public tests: {exc}", flush=True)
    sys.exit(2)
passed = 0
for case in cases:
    try:
        result = subprocess.run([str(exe), case], timeout=8, cwd=HERE)
        passed += result.returncode == 0
        if result.returncode < 0 and os.name != "nt":
            print(f"FAIL {case}: crashed (signal {-result.returncode})", flush=True)
        elif result.returncode not in (0, 1):
            print(f"FAIL {case}: exit code {result.returncode}", flush=True)
    except subprocess.TimeoutExpired:
        print(f"FAIL {case}: timeout", flush=True)
    except OSError as exc:
        print(f"FAIL {case}: {exc}", flush=True)
print(f"{passed}/{len(cases)} public cases passed.")
sys.exit(0 if passed == len(cases) else 1)
