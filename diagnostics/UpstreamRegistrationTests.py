"""Check that the S2_TEST regressions of UpstreamBugTests are registered in CTest."""
import pathlib
import sys
import argparse
import json
import subprocess
import tempfile

GAME_REQUIREMENTS = {"database", "resources", "game-directory"}


def query_inventory(ctest, build_dir, config):
    # Older CTest truncates LastTest.log even for --show-only. Read the real
    # generated test tree as a subdirectory of a disposable query root, so
    # that CTest's own reports never share the running parent's build root.
    directory = pathlib.Path(build_dir).resolve().as_posix()
    delimiter = "="
    while f"]{delimiter}]" in directory:
        delimiter += "="
    with tempfile.TemporaryDirectory(prefix="s2-ctest-inventory-") as temporary:
        pathlib.Path(temporary, "CTestTestfile.cmake").write_text(
            f"subdirs([{delimiter}[{directory}]{delimiter}])\n", encoding="utf-8")
        command = [ctest, "--test-dir", temporary, "--show-only=json-v1"]
        if config:
            command += ["-C", config]
        return subprocess.run(command, capture_output=True, encoding="utf-8", errors="replace", timeout=30)


def manifest(executable):
    result = subprocess.run([executable, "--ctest-manifest"], capture_output=True,
                            encoding="utf-8", errors="replace", timeout=60)
    if result.returncode:
        raise AssertionError(f"{executable} --ctest-manifest failed: {result.stderr.strip()}")
    tests = {}
    for line in result.stdout.splitlines():
        name, requirements, _labels, _timeout = line.split("\t")
        tests[name] = set(requirements.split(",")) - {"-"}
    return tests


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--build-dir", type=pathlib.Path)
    parser.add_argument("--ctest", default="ctest")
    parser.add_argument("--config", default="")
    parser.add_argument("--check-configured", choices=("0", "1"), default="0")
    parser.add_argument("--native-audio", choices=("0", "1"), default="0")
    args = parser.parse_args()
    if args.check_configured == "0":
        print("PASS: UpstreamBugTests is not part of this build")
        return 0
    if args.build_dir is None:
        parser.error("--build-dir is required for the configured test check")
    result = query_inventory(args.ctest, args.build_dir, args.config)
    if result.returncode:
        print(f"FAIL: cannot inspect configured CTest inventory: {result.stderr.strip()}")
        return 1
    inventory = json.loads(result.stdout)["tests"]
    configured = {test["name"]: test for test in inventory}
    broken = sorted(name for name in configured
                    if name.endswith(("_NOT_BUILT", "_DISCOVERY_FAILED")))
    if broken:
        print(f"FAIL: test discovery did not run: {broken}")
        return 1
    executables = {test["command"][0] for test in inventory
                   if test.get("command") and pathlib.Path(test["command"][0]).stem == "UpstreamBugTests"}
    if len(executables) != 1:
        print(f"FAIL: expected one discovered UpstreamBugTests executable, found {sorted(executables)}")
        return 1
    declared = manifest(executables.pop())
    # Tests without game data must run everywhere, including CI without assets.
    expected = {name for name, needs in declared.items() if not needs & GAME_REQUIREMENTS}
    missing = sorted(expected - configured.keys())
    if missing:
        print(f"FAIL: {len(missing)} resource-free regressions are absent from configured CTest: {missing}")
        return 1
    print(f"PASS: all {len(expected)} resource-free regressions of {len(declared)} declared are configured")
    audio = []
    for test in inventory:
        properties = {item["name"]: item["value"] for item in test.get("properties", [])}
        if "native-audio" not in properties.get("LABELS", []):
            continue
        audio.append(test["name"])
        disabled = bool(properties.get("DISABLED", False))
        if disabled != (args.native_audio == "0"):
            print(f"FAIL: {test['name']} native-audio availability disagrees with the configured backend "
                  f"(native={args.native_audio}, disabled={disabled})")
            return 1
    if not audio:
        print("FAIL: no native-audio regressions were identified in configured CTest")
        return 1
    print(f"PASS: {len(audio)} native-audio regressions match backend availability={args.native_audio}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
