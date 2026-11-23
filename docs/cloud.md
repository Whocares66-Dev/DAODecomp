# A cloud worker VM (GCP)

A Windows VM can take a share of the work off the main machine. The coordinator owns the queue, claims, triage
and filing decisions. It validates returned work against the live repository before installation.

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

## Batches

Run these commands from the coordinator repository.

```powershell
python tools/cloud/batch.py send --n 200
python tools/cloud/batch.py status
python tools/cloud/batch.py collect
```

`send` reserves work and publishes the update, queue context and manifest. On the VM, `batch_host.py serve` activates each delivery and starts a driver for each unfinished wave with work. If a driver exits early, the next pass starts it again. `status` reads the VM on demand and lists each wave, its job count and its remaining jobs. `collect` requests an export at the saved cursors and files results locally. Use `batch.py run` for recurring transfers.

The `vm-agent` session manages VM health, logins, disk and workload and messages the coordinator when it needs action.

## Builder and header deduplication agents

Run these commands from the coordinator repository. Use a fresh slug for each dispatch.

```powershell
pwsh -NoProfile -File tools/cloud/vm.ps1 -Do start
python tools/cloud/remote_agent.py start gfx-headers scratch/gfx-brief.md --model gpt-6.2-astra --effort high
python tools/cloud/remote_agent.py status
python tools/cloud/remote_agent.py status gfx-headers
python tools/cloud/remote_agent.py fetch gfx-headers
python tools/cloud/remote_agent.py apply gfx-headers
```

The VM clones its mirror into a private baseline, applies the batch update for local master, the working-tree overlay and packet inputs, and hashes the resulting files. The detached Codex process works in `C:\dao\agents\<slug>` with workspace-write and a temporary directory inside that copy. The Windows Server worker uses Codex's unelevated restricted-token sandbox, which works without administrator setup. It uses the provisioned compiler, executable, facts and batch supervisor's Codex login. The VM agent manages VM operations. [Windows sandbox implementations](https://learn.chatgpt.com/docs/windows/windows-sandbox)

Write paths relative to the repository root. In a remote brief, “install under the filing lock” means **leave the final files in the private copy and stop**. The coordinator owns installation into the live repository. Source and header edits can be returned by default. To authorize a builder to return tool edits, include the following line on its own in the brief.

```text
Remote-Agent-Allow: tools
```

After Codex exits, the VM compares its worktree with the dispatch snapshot. It checks changed headers, class owners, changed translation units and transitive dependents using the baseline checker. Status includes the VM CPU percentage, completed command count, last agent message and exit state. Fetch after the run finishes. Reports, JSONL, stderr, the patch archive and any verification receipt land in `build/out/remote-agents/<slug>/`. Failed checks are available for inspection. A deletion in the patch scope or an unauthorized tool edit prevents filing.

Apply works offline. Under the filing lock it compares every destination with its dispatch hash, including the expected absence of newly added files. A conflict lists the affected paths so a fresh run can use the current base. A valid VM fingerprint covering the live verification plan and compiler inputs is recorded as `vm-reused`. Missing or stale evidence triggers the local class and dependent checks. Tool changes receive a local review path, including syntax checks on Python files. Keep tool-specific behavioral tests in the builder brief. The patch and `applied.json` are committed together in the class filing NTFS transaction. Repeating apply returns the existing filing record.
