"""Scale the pipeline's VM agents by the VM's own CPU, as drive.py's machine limit does for this machine.

    python tools/cloud/vm_scaler.py --start 64 --low 85 --high 95

Every minute: the VM's CPU over 15 seconds (Windows' processor counter, through the same IAP tunnel and OpenSSH as
tools/cloud/remote.py). Below --low the VM's cap grows by --step; above --high it shrinks by --step; in between it
holds. The cap goes to build/control.json's "caps": {"vm": N}, which drive.py reads live: a lower cap only stops new
VM jobs; a running agent is never stopped.
"""
import argparse
import json
import os
import subprocess
import sys
import time
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import remote  # noqa: E402

CONTROL = remote.daodb.REPO / 'build' / 'control.json'
CPU = ('powershell -NoProfile -Command "(Get-Counter \'\\Processor(_Total)\\% Processor Time\' -SampleInterval 5 '
       '-MaxSamples 3).CounterSamples | Measure-Object CookedValue -Average | ForEach-Object { [int]$_.Average }"')


def vm_cpu():
    r = subprocess.run([*remote.ssh_base('ssh'), '-T', remote.user_host(), CPU], stdin=subprocess.DEVNULL,
                       capture_output=True, text=True, timeout=120)
    return int(r.stdout.strip().splitlines()[-1]) if r.returncode == 0 and r.stdout.strip() else None


def set_cap(n):
    """Read-modify-write control.json's caps.vm, leaving every other setting as it is."""
    try:
        c = json.loads(CONTROL.read_text(encoding='utf-8'))
    except (OSError, ValueError):
        c = {}
    if c.get('stop'):
        return False
    c.setdefault('caps', {})['vm'] = n
    tmp = CONTROL.with_suffix('.vm-scaler.tmp')
    tmp.write_text(json.dumps(c), encoding='utf-8')
    os.replace(tmp, CONTROL)
    return True


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--start', type=int, default=64)
    ap.add_argument('--low', type=int, default=85)
    ap.add_argument('--high', type=int, default=95)
    ap.add_argument('--step', type=int, default=8)
    ap.add_argument('--min', type=int, default=8)
    ap.add_argument('--max', type=int, default=192)
    ap.add_argument('--every', type=int, default=60)
    a = ap.parse_args()
    cap = a.start
    set_cap(cap)
    print('[%s] vm: start at %d agents' % (time.strftime('%H:%M:%S'), cap), flush=True)
    while True:
        time.sleep(a.every)
        try:
            cpu = vm_cpu()
        except Exception as e:  # a lost tunnel or a VM restart: try again next minute
            print('[%s] vm: no CPU reading (%s)' % (time.strftime('%H:%M:%S'), type(e).__name__), flush=True)
            continue
        if cpu is None:
            continue
        new = cap + a.step if cpu < a.low else cap - a.step if cpu > a.high else cap
        new = max(a.min, min(a.max, new))
        if new != cap and set_cap(new):
            print('[%s] vm: CPU %d%%; agents %d -> %d' % (time.strftime('%H:%M:%S'), cpu, cap, new), flush=True)
            cap = new
        else:
            print('[%s] vm: CPU %d%%; agents %d' % (time.strftime('%H:%M:%S'), cpu, cap), flush=True)


if __name__ == '__main__':
    raise SystemExit(main())
