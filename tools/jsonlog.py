"""Append a line to a shared log file under a lock, so many agents and the driver can write at once."""
import os
import time
from pathlib import Path


def append(path, line, timeout=30):
    path = Path(path)
    path.parent.mkdir(parents=True, exist_ok=True)
    lock = path.with_suffix(path.suffix + '.lock')
    deadline = time.time() + timeout
    while True:
        try:
            fd = os.open(str(lock), os.O_CREAT | os.O_EXCL | os.O_WRONLY)
            break
        except (FileExistsError, PermissionError):  # Windows: a lock being deleted reads as access denied
            if time.time() > deadline:  # a writer died holding it: take it over
                try:
                    lock.unlink()
                except OSError:
                    pass
                deadline = time.time() + timeout
            time.sleep(0.02)
    try:
        with open(path, 'a', encoding='utf-8') as f:
            f.write(line.rstrip('\n') + '\n')
    finally:
        os.close(fd)
        try:
            lock.unlink()
        except OSError:
            pass
