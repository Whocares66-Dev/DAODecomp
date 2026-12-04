"""Append a line to a shared log file under a lock, so many agents and the driver can write at once."""

import os
import re
import time
from pathlib import Path


_HOME = os.path.basename(os.path.expanduser("~"))
_SEP = "(?:" + re.escape(chr(92)) + "|/)+"
# the user's home directory, however it is spelled (C:\Users\<name>, C:\\Users\\<name> in JSON, /c/Users/<name>):
# agents quote paths in their reports, and these logs are committed (the user's rule: no personal details in git)
_HOME_RE = (
    re.compile(r"(?i)(?:[a-z]:|/[a-z])" + _SEP + "users" + _SEP + re.escape(_HOME))
    if _HOME
    else None
)


def scrub(text):
    return _HOME_RE.sub("~", text) if _HOME_RE else text


def append(path, line, timeout=30):
    line = scrub(line)
    path = Path(path)
    path.parent.mkdir(parents=True, exist_ok=True)
    lock = path.with_suffix(path.suffix + ".lock")
    deadline = time.time() + timeout
    while True:
        try:
            fd = os.open(str(lock), os.O_CREAT | os.O_EXCL | os.O_WRONLY)
            break
        except (
            FileExistsError,
            PermissionError,
        ):  # Windows: a lock being deleted reads as access denied
            if time.time() > deadline:  # a writer died holding it: take it over
                try:
                    lock.unlink()
                except OSError:
                    pass
                deadline = time.time() + timeout
            time.sleep(0.02)
    try:
        with open(path, "a", encoding="utf-8") as f:
            f.write(line.rstrip("\n") + "\n")
    finally:
        os.close(fd)
        try:
            lock.unlink()
        except OSError:
            pass
