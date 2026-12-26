"""The two helpers of the Sonic Adventure tools that elf.py uses."""
from pathlib import Path


def content(path):
    return Path(path).read_bytes()


def fail(*problems):
    raise SystemExit('\n'.join(str(problem) for problem in problems))
