"""Run the assigned source-job checker and checkpoint the files it measured."""

import sys

import daodb
import source_jobs


if __name__ == "__main__":
    raise SystemExit(source_jobs.tracked_check(daodb.REPO, sys.argv[1]))
