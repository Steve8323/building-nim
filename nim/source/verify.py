"""Rebuild both independent Building Nim checkers and run the full-height test."""
from pathlib import Path
import os
import shutil
import subprocess
import sys
import tempfile

root = Path(__file__).resolve().parent


def verify():
    if not __debug__:
        raise SystemExit("Enable Python assertions")
    with tempfile.TemporaryDirectory() as tmp:
        for file in ("symbolic.c", "infinite.c", "replay.sh", "grundy.py"):
            shutil.copyfile(root / file, Path(tmp) / file)
        commands = [
            ("sh", "replay.sh"),
            (os.environ.get("CC", "cc"), "-std=c11", "-O3", "-Wall", "-Wextra",
             "infinite.c", "-o", "infinite"),
            ("./infinite",),
            (sys.executable, "-BS", "grundy.py"),
        ]
        for command in commands:
            subprocess.run(command, cwd=tmp, check=True)


if __name__ == "__main__":
    verify()
