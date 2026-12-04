"""One detached local owner multiplexes VM jobs on Remote's single SSH dispatcher."""

import math
import sys
import time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

from drive_config import vm_target
from drive_jobs import FileLock, atomic_json, contain_worker, detach, read


def inbox_for(repo, instance):
    return repo / "build/jobs" / ("worker-" + "@".join(vm_target(instance)))


def cpu_sample(repo, instance):
    try:
        sample = read(inbox_for(repo, instance) / "cpu.json")
        if sample and 0 <= time.time() - sample["at"] < 15:
            total, idle = sample["times"]
            if math.isfinite(total) and 0 <= idle <= total:
                return total, idle
    except (OSError, KeyError, ValueError, TypeError):
        pass  # unavailable telemetry holds the previous machine limit
    return None


class SharedRemote:
    def __init__(self, folder, instance="dao-worker-1"):
        self.folder = folder
        self.repo = folder.parents[3]
        self.instance = instance
        self.inbox = inbox_for(self.repo, instance)
        self.inbox.mkdir(exist_ok=True)

    def run(self, **request):
        from cloud.remote import RemoteError

        name = self.folder.name
        atomic_json(self.inbox / (name + ".request"), request)
        reply = self.inbox / (name + ".reply")
        check = 0
        while True:
            result = read(reply)
            if result is not None:
                reply.unlink()
                if "error" in result:
                    raise RemoteError(result["error"])
                contain_worker()  # local checker and accept subprocesses belong to this job
                return result["value"]
            if time.monotonic() >= check:
                lock = FileLock(self.inbox / "broker.lock")
                if lock.acquire():
                    lock.close()
                    detach(
                        [
                            sys.executable,
                            str(self.repo / "tools/drive_vm.py"),
                            str(self.inbox),
                            self.instance,
                        ],
                        self.repo,
                    )
                check = time.monotonic() + 2
            time.sleep(0.2)


def broker(inbox, instance):
    from cloud.remote import Remote, RemoteError

    lock = FileLock(inbox / "broker.lock")
    if not lock.acquire():
        return
    # The pre-upgrade dispatcher uses a different mailbox and understands only OpenAI API jobs.
    # Leave its SSH session to finish outstanding requests before opening this instance's dispatcher.
    legacy = inbox.parent / "vm" / "broker.lock"
    if (
        vm_target(instance) == vm_target("dao-worker-1")
        and inbox.name != "vm"
        and legacy.exists()
    ):
        prior = FileLock(legacy)
        while not prior.acquire():
            time.sleep(0.5)
        prior.close()
    remote = Remote(instance)

    def execute(path):
        try:
            result = dict(value=remote.run(**read(path)))
        except Exception as exc:
            result = dict(
                error=str(exc) if isinstance(exc, RemoteError) else type(exc).__name__
            )
        atomic_json(path.with_suffix(".reply"), result)
        path.unlink()

    try:
        # A lost connection cannot be replayed safely. Let the owner's normal VM retry policy decide.
        for path in inbox.glob("*.working"):
            if not path.with_suffix(".reply").exists():
                atomic_json(
                    path.with_suffix(".reply"),
                    dict(error="VM transport exited during request"),
                )
            path.unlink()
        with ThreadPoolExecutor(max_workers=256) as pool:
            active = set()
            idle = time.monotonic()
            next_sample = 0
            sample = None
            while True:
                if sample is not None and sample.done():
                    try:
                        atomic_json(
                            inbox / "cpu.json",
                            dict(at=time.time(), times=sample.result()),
                        )
                    except Exception:
                        pass  # missing/stale telemetry holds capacity; jobs own transport retry
                    sample = None
                if active and sample is None and time.monotonic() >= next_sample:
                    next_sample = time.monotonic() + 2
                    sample = pool.submit(remote.cpu)
                for task in list(active):
                    if task.done():
                        task.result()
                        active.remove(task)
                for req in inbox.glob("*.request"):
                    path = req.with_suffix(".working")
                    req.rename(path)
                    active.add(pool.submit(execute, path))
                if active:
                    idle = time.monotonic()
                elif time.monotonic() - idle > 10:
                    return
                time.sleep(0.15)
    finally:
        remote.close()
        lock.close()


if __name__ == "__main__":
    broker(Path(sys.argv[1]), sys.argv[2] if len(sys.argv) > 2 else "dao-worker-1")
