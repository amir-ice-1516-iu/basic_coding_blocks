"""Run only the curated lab entry points. Never discover legacy tests."""
import argparse
from pathlib import Path
import re
import subprocess
import sys


ROOT = Path(__file__).resolve().parents[1]


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("topics", metavar="N", nargs="*", type=int,
                        help="topic numbers 1–33; omit to run all")
    parser.add_argument("--demo", action="store_true", help="also run each terminal demo")
    args = parser.parse_args()
    topics = sorted(set(args.topics or range(1, 34)))
    if any(not 1 <= n <= 33 for n in topics):
        parser.error("topic numbers must be between 1 and 33")
    directories = {}
    for folder in ROOT.iterdir():
        found = re.fullmatch(r"(\d+)_.*", folder.name)
        if folder.is_dir() and found and not folder.is_symlink():
            number = int(found[1])
            if number in topics:
                if number in directories:
                    parser.error(f"multiple entries for topic {number}")
                directories[number] = folder
    failed = []
    for number in topics:
        folder = directories.get(number)
        lesson = folder / "lab" if folder is not None else None
        if (lesson is None or lesson.is_symlink()
                or not all((lesson / name).is_file() and not (lesson / name).is_symlink()
                           for name in ("block.py", "test_block.py"))):
            print(f"{number:02d}: curated lab files missing", file=sys.stderr)
            failed.append(number)
            continue
        print(f"\n{number:02d} · {folder.name}", flush=True)
        commands = [["-m", "unittest", "discover", "-s", "lab", "-p", "test_block.py", "-v"]]
        if args.demo:
            commands.insert(0, ["lab/block.py"])
        try:
            for command in commands:
                subprocess.run([sys.executable, *command], cwd=folder, check=True, timeout=45)
        except (subprocess.CalledProcessError, subprocess.TimeoutExpired):
            failed.append(number)
    if failed:
        print(f"Failed topics: {', '.join(map(str, failed))}", file=sys.stderr)
        return 1
    print(f"Passed {len(topics)} topic(s).")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
