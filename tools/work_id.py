"""Wire identities stay readable. Filesystem keys are bounded, case-sensitive hashes."""

import hashlib
from pathlib import PureWindowsPath
import re

WORK = {
    "functions": {"function"},
    "classes": {"class"},
    "both": {"function", "class"},
    "adopt": {"adopt"},
    # every kind at once: work of all kinds exists together, and one kind at a time left machines idle (2026-11-22)
    "all": {"function", "class", "adopt"},
}


def kind(job):
    return job.partition(":")[0] if ":" in job else "function"


def validate(job):
    if re.fullmatch(r"0x[0-9A-F]{8}", job):
        return job
    prefix, _, target = job.partition(":")
    if prefix == "class" and re.fullmatch(r"[A-Za-z_]\w*(?:::[A-Za-z_]\w*)*", target):
        return job
    if prefix == "adopt" and re.fullmatch(
        r"(?:src/[^/]+/[^/]+\.cpp|include/(?:[^/]+/)*[^/]+\.h)", target
    ):
        if all(
            re.fullmatch(r"[\w .()+,-]+", p)
            and not p.endswith((".", " "))
            and not PureWindowsPath(p).is_reserved()
            for p in target.split("/")
        ):
            return job
    raise ValueError("invalid work identifier: %r" % job)


def key(job):
    return int(job, 16) if kind(job) == "function" else validate(job)


def filename(job):
    if kind(job) == "function":
        return validate(job)
    return kind(job) + "-" + hashlib.sha256(validate(job).encode()).hexdigest()[:32]


def selected(job, work):
    return kind(job) in WORK[work]
