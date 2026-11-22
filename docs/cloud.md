# A cloud worker VM (GCP)

A Windows VM can take a share of the work off the main machine. It is a **worker**, not a second coordinator: the
queue, claims, triage and `build/` stay on the main machine, and nothing the VM produces is filed until the main
machine's own `daocheck` has checked it.

## Pieces

- `tools/cloud/vm.ps1`: `status`, `create`, `start`, `stop`, `delete`, `password`, `upload` (`gcloud` underneath;
  the project is whatever `gcloud config get-value project` says).
- `tools/cloud/provision.ps1`: the VM's startup script, run on every boot, skipping what is done. Installs Python
  3.11, Git and the VC 2005 runtime, clones this repo from a git bundle in the bucket (the repo is private; the VM has no GitHub credentials), and unpacks from the private bucket: the toolchain
  (`msvc8`, its two updates, PhysX; not the original downloads), `third_party/`, Ghidra's facts and vtables stores,
  addr-lib-agent's tables (copied as files, so the VM needs no access to that repo) and the exe. It sets `DAO_EXE`,
  `DAO_ADDRLIB` and `CHAIN_CACHE` to point at them. Log on the VM: `C:\dao\provision.log`.
- The bucket `gs://<project>-dao-inputs`: uniform access, public access prevented. The exe and the toolchain are
  never in git.

## Access

The default firewall rules for RDP and SSH are limited to Google's IAP range (35.235.240.0/20), so the VM is reached
only through `gcloud` tunnels (`gcloud compute ssh ... --tunnel-through-iap`, `gcloud compute start-iap-tunnel ... 3389`)
signed in as the project's owner. SSH is on through the `enable-windows-ssh=TRUE` metadata.

## Before it does real work

A smoke test: `daocheck` on a few hundred files of `src/` on the VM must give the same verdict as on the main machine,
file for file. A compiler that differs anywhere makes every result from it worthless.

## Cost

Stop the VM when it is idle (`vm.ps1 -Do stop`): a stopped VM bills only its disk. `c2d-highcpu-8` with the Windows
licence is roughly US$0.65 an hour; 32 cores about $2.65, or about $1.80 as a spot VM (`-Spot`). Check current prices
before relying on these.

Scaling up: `c2d-highcpu-32` (the script's default). Chosen 2026-11-21 over `n2-highcpu-32` (32 GB, about $0.40 an hour less): the faster cores are worth the difference on compile-bound work, and 64 GB is more than enough.
