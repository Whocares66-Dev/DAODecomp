"""Run the ordinary function checker with the job's private headers first."""

import os
from pathlib import Path
import sys

import class_edits
import daocheck
import daodb


if __name__ == "__main__":
    folder = Path(sys.argv[1]).resolve().parent
    if (
        folder.is_relative_to(daodb.REPO / "scratch")
        and (folder / class_edits.REQUEST).is_file()
    ):
        local = folder.parent == daodb.REPO / "scratch" and folder.name.startswith("0x")
        state = daodb.REPO / "build/work-packets" / folder.name / "class-bases.json"
        bases = class_edits.read(state if local else folder / class_edits.BASES, {})
        try:
            added = class_edits.checkout_requested(daodb.REPO, folder, bases)
        except ValueError as exc:
            sys.exit(str(exc))
        if added:
            if local:
                class_edits.jobs.put(state, class_edits.encode(bases | added))
            print("Checked out " + ", ".join(sorted(added)), file=sys.stderr)
    class_edits.mirror(daodb.REPO, folder)
    os.environ.update(class_edits.environment(folder))
    old = class_edits.read(folder / "best.json")
    status = daocheck.main()
    if (
        (folder / class_edits.BASES).is_file()
        and (folder / "best.cpp").is_file()
        and class_edits.read(folder / "best.json") != old
    ):
        saved = dict(
            hash=class_edits.digest((folder / "best.cpp").read_bytes()),
            changes=class_edits.proposal(folder),
        )
        class_edits.jobs.put(
            folder / "best-class-edits.json", class_edits.encode(saved)
        )
    raise SystemExit(status)
