#!/usr/bin/env python3
"""Run the project's tests from an existing build directory (stdlib only).

Examples:
  python3 tools/run-tests.py                         all tests of the default build
  python3 tools/run-tests.py --quick                 skip tests labelled extended
  python3 tools/run-tests.py --game-dir /games/ss    also register tests that need game data
  python3 tools/run-tests.py -R AIContactCache       tests whose name matches a regex
  python3 tools/run-tests.py --list -L native-display
  python3 tools/run-tests.py --build -j 8            build first, then run 8 tests at a time
  python3 tools/run-tests.py -- --repeat until-fail:3   extra arguments for ctest
"""
import argparse
import os
from pathlib import Path
import shutil
import subprocess
import sys

ROOT = Path(__file__).resolve().parent.parent


def default_build_dir():
    if sys.platform == "win32":
        return ROOT / "build"
    if sys.platform == "darwin":
        return ROOT / "build-mac"
    return ROOT / "build-linux"


def run(command):
    print("+ " + subprocess.list2cmdline([str(part) for part in command]), flush=True)
    return subprocess.call([str(part) for part in command])


def main():
    parser = argparse.ArgumentParser(
        description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--build-dir", type=Path, default=default_build_dir(),
                        help="configured CMake build directory (default: %(default)s)")
    parser.add_argument("--config", default="Release",
                        help="configuration for multi-config generators (default: %(default)s)")
    parser.add_argument("--game-dir", type=Path,
                        help="copy of the original Silent Storm 1.2 data; reconfigures S2_GAME_DIR")
    parser.add_argument("--build", action="store_true", help="build before running the tests")
    parser.add_argument("--list", action="store_true", help="only list the matching tests")
    parser.add_argument("--quick", action="store_true", help="exclude tests labelled extended")
    parser.add_argument("-R", "--regex", help="run tests whose name matches this regex")
    parser.add_argument("-E", "--exclude", help="skip tests whose name matches this regex")
    parser.add_argument("-L", "--label", help="run tests with a label matching this regex")
    parser.add_argument("-j", "--jobs", type=int, default=1, help="tests to run in parallel (default: 1)")
    parser.add_argument("--timeout", type=int, default=300,
                        help="default per-test timeout in seconds (default: %(default)s)")
    parser.add_argument("ctest_args", nargs="*", help="arguments after -- are passed to ctest")
    args = parser.parse_args()

    build = args.build_dir.resolve()
    if not (build / "CMakeCache.txt").exists():
        parser.error(f"{build} is not a configured build directory; see docs/build.md or pass --build-dir")
    cmake = shutil.which("cmake")
    ctest = shutil.which("ctest")
    if not cmake or not ctest:
        parser.error("cmake and ctest must be on PATH")

    if args.game_dir:
        game = args.game_dir.resolve()
        if not (game / "game.db").exists() or not (game / "res").is_dir():
            parser.error(f"{game} has no game.db and res/ of the original game")
        options = [f"-DS2_GAME_DIR={game.as_posix()}"]
        if sys.platform != "win32":
            # Portable resource tests read this package; its directory is the resource root.
            options += [f"-DS2_GAME_DB_PATH={(game / 'game.db').as_posix()}",
                        f"-DS2_RESOURCE_PACKAGE_PATH={(game / 'res' / 'Waypoints.res').as_posix()}"]
        if run([cmake, *options, build]):
            return 1
    if args.build and run([cmake, "--build", build, "--config", args.config, "--parallel"]):
        return 1

    command = [ctest, "--test-dir", build, "-C", args.config, "--timeout", str(args.timeout)]
    if args.list:
        command.append("-N")
    else:
        command += ["--output-on-failure", "--no-tests=error", "--parallel", str(args.jobs)]
    if args.regex:
        command += ["-R", args.regex]
    if args.exclude:
        command += ["-E", args.exclude]
    if args.label:
        command += ["-L", args.label]
    if args.quick:
        command += ["-LE", "extended"]
    command += args.ctest_args

    environment = os.environ.copy()
    if sys.platform.startswith("linux") and not environment.get("DISPLAY") and not args.list:
        print("note: DISPLAY is not set; tests labelled native-display need X11 "
              "(CI uses .github/scripts/test-linux.sh with xvfb)", file=sys.stderr)
    print("+ " + subprocess.list2cmdline([str(part) for part in command]), flush=True)
    return subprocess.call([str(part) for part in command], env=environment)


if __name__ == "__main__":
    sys.exit(main())
