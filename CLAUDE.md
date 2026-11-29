# DAODecomp: project context

A byte-accurate decompilation of Dragon Age: Origins, `DAOrigins.exe` GOG 1.05.13263.0 (the PDB path says `DragonAge.pdb`): C++ that compiles with Visual C++ 2005 SP1 to the same bytes as the original, one function at a time. Modelled on the Fallout: New Vegas decompilation (`C:\modding\fnv_decomp`; its comparer is the base of `tools/coff.py`) and the f3decomp agent workflow (https://f3decomp.com/agents.md). This project is licensed under GPL 3.0; see `LICENSE`.

- **Agents decompiling a function:** `docs/DECOMP_AGENT.md` is the canonical decompilation procedure (with `AGENTS.md` kept in sync for tool/CLI entry points), and `docs/compiler_tips.md` is what we know about VC8 SP1.
- **Coordinating** (picking work, running agents, filing results, improving tools): this file.

## What is where

| Path | What |
|---|---|
| `tools/daocheck.py` | compile a candidate, compare each `// FUNCTION: 0x...` with the exe: MATCH or an aligned diff |
| `tools/packet.py` | one function's work packet (instructions, decompile, callees, data, class layout) |
| `tools/next.py` | pick or claim the easiest open engine function |
| `tools/accept.py` | file a MATCH into `src/`, or record a give-up in `build/attempts/` |
| `tools/verify.py` | re-check everything in `src/` |
| `tools/drive.py` | the pipeline: queue, tiers, escalation, triage, live control (see "Running agents") |
| `tools/apiworker.py` | one agent: a Messages API loop whose tools are pinned to its function |
| `tools/triage.py` | review what the pipeline could not settle; requeue with a hint and tier, or drop |
| `tools/recheck.py` | file earlier give-ups that match after a checker fix |
| `tools/gitsync.py` | the pipeline's commit and push, through the user's guard |
| `tools/daodb.py` | read-only access to what the sibling projects know (names, subsystems, signatures, structs, Ghidra facts) |
| `tools/header_gate.py` | a header change against the exe: each changed header compiled alone, sizes against traced allocations, vftable slot counts and names against RTTI, duplicate definitions (`. <base> HEAD`) |
| `tools/exe_class.py`, `tools/alloc_sites.py` | one class from the exe: RTTI vftable with library names, allocation sizes and their sites |
| `tools/alloc_index.py` | the one allocation finder: every heap allocation in the exe traced (capstone) to its constructor and final vftable (also the exe image and disassembler the function tools read); `classcheck.allocation_sizes`, the gate and `alloc_sites` ask it |
| `tools/member_witness.py` | every `[this+N]` access in a class's own functions, with width and instruction: the comparison's own accesses (`header_gen.Evidence.facts_for`), the evidence a header member needs |
| `tools/subobject_witness.py` | composite subobject members (`ECString`, `ECDynArray<T>`, `std::vector`, bases, etc.) extracted directly from a class's constructors, copy constructors, and destructors in the exe |
| `tools/header_topo.py` | topological dependency DAG, Tarjan SCCs, and stand-in poison-pill audit (`namespace std`, `#define std`, `Legacy/`, duplicate class definitions) across `include/` |
| `tools/exe_functions.py` | one function's facts: the library's name, its `signature` row parsed, `ret N`, whether the body reads ecx first (used by `method_check`, `fill_headers`, the gate) |
| `tools/reach_compare.py` | a branch against master over the whole reach of the headers it changes: every function matched before and not after; `--split-standins` separates clean regressions (`LOST_CLEAN`, hard fail) from legacy stand-in debt (`LOST_STANDIN`, queued for adoption) and registered declaration-count flips (`LOST_FLAKY`, `dev/decl-count-flaky.txt`) |
| `tools/header_spans.py` | header text, one implementation: class spans, the scope at a position, parameter splitting, the pad pattern, the lines a change touches, the include closure (`reverse_closure`) |
| `tools/header_gen.py --compare` (`header_compare`, `header_measure`, `header_cv`, `header_spans`) | every declaration measured by VC8 in the units that use it (CodeView: members' offsets, widths, signedness, bases, slots, sizes), compared with every exe witness; `--classes all` about 25 min with 8 jobs |
| `tools/compare_subset.py`, `tools/header_triage.py` | the comparison for a class list, compiling only the units that can see those classes (one class ~45 s); the contradictions in include/ grouped by header |
| `tools/method_check.py` | method declarations with `// 0xADDR` against the exe: the library's name there, `ret N` against the declared stack bytes (hidden result pointer counted), `static` against a body that reads ecx, parameter count against a `signature` row (`<base>` for a branch's changes, `--all <headers>`) |
| `tools/strict_lines.py` | the strict check of a header change: every member line it adds or changes must be `agrees` in the comparison (offset and width; unproven or ambiguous fails; `pad_*` exempt), plus `method_check` on its method lines (`<compare-dir> <base>`) |
| `tools/fill_headers.py` | the header generator: fills every include/ header from exe facts only: witnessed members split pad arrays (typed only as the instructions show), library-named methods with a signature row matching ret N and the call sites' ecx; then recompiles and checks every class's size and every new member's offset (reports in build/fillhdr-work) |
| `src/<Subsystem>/0xADDR_Name.cpp` | matched functions, one a file, each with its own declarations |
| `build/attempts.jsonl` | every finished attempt: model, checks, score, notes |
| `docs/` | project reference only: toolchain, compiler knowledge, build recipes, agent procedures |
| `dev/` | notes, findings, records, measurements, to-do lists, reports to addr-lib-agent: never in `docs/` |

## Sources (read only)

- Names, IDs, comments: `C:\project\DAOAddressLibrary\data\addresses.csv`. Names live there only; a name we find is sent to addr-lib-agent (ID, address, name, evidence), never kept as a second list here.
- Subsystems (scope): `data/subsystems.csv` there. Engine = every bucket not `ThirdParty:`, `Compiler:` or `Linker:`. Middleware (Scaleform, STL, PhysX, CRT...) comes later.
- Signatures: `data/ghidra_fixes.csv` (`signature` rows were read from the code; others are Ghidra's guesses). Layouts: `data/structs.csv`.
- Ghidra's decompile and disassembly: the facts store `%LOCALAPPDATA%\paragon-chain\facts` (written by DAOAddressLibrary's `tools/facts_dump.py`), and live, the `ghidra-dao` MCP server (`.mcp.json`, port 8090; started by DAOLib's `tools\ghidra-mcp.ps1`). Only addr-lib-agent writes to the Ghidra database.
- The exe: `C:\project\DAOAddressLibrary\game\gog\DAOrigins.exe` (`DAO_EXE` overrides). Never commit it or any bytes of it.

The user's rule for all repositories: each agent keeps one repository; read others, write only a note under their `dev\`.

## Editing tools while the pipeline runs

Every agent runs `tools/*.py` live: an edit is in use the moment it is written. Write the change to a scratch copy, `python -c "import ast; ast.parse(open(f).read())"` it and check it on a known file (`python tools/daocheck.py scratch/cal/c.cpp`) before it replaces the real one. On 2026-11-20 a quoting slip broke daocheck.py for 30 s and spoiled 22 attempts (requeued). Pass compiler options from Python or PowerShell, not Git Bash: Bash rewrites an argument starting with `/` (`--flags "/O2 ..."`) into a path, and cl then silently compiles unoptimised. Agents now wait out a traceback from inside `tools/` instead of acting on it, but a broken tool still costs time.

## Naming inconsistencies

The user, 2026-11-20: "any naming inconsistencies should be reported to addr-lib-agent and reconciled." A name the checker wants that C++ cannot declare truthfully (agents note it as `NAME:`; the pipeline sends those to triage) is checked in the exe by the coordinator, then sent to addr-lib-agent with the evidence (bulky lists under `dev/to-addr-lib-<date>-*.tsv`). Never forward an agent's claim unchecked. Checker leniency in `tools/daodb.py` `names_agree` is a stopgap until the library is reconciled, not a fix; the current ones and what retires each:

- template arguments on the function's own name: compare only that name (445 name/signature contradictions sent 2026-11-20);
- `scalar deleting destructor` against `~Class` or another class's deleting destructor (59 renamed upstream 2026-11-20; folding across a hierarchy stays, since the bytes are compared anyway);
- a function filling several vftable slots, or tiny: folded virtuals, one address for several source names (inherent, stays);
- a call to a free function the library gives a `__thiscall` signature (an LTCG convention: its first argument in ecx, e.g. ResetWideStringStream 0x0050F440, addr-lib issue #12): the caller may declare it as a member, and only the function's own name is compared; its own body is set aside for the whole-program build;
- a constructor named `X::X_Suffix` (17 overloads whose parameter types are unknown upstream): accepted as `X::X`; send addr-lib-agent the real parameter types as functions calling them match;
- compiler-made static-init guards (`$S1`): no name to compare;
- out-of-line code a file emits for another function (a stand-in's inline helper): a warning, checked when that function is decompiled;
- function-local statics `Class::?1??Func::var` read as `Class::Func::var` (a demangling gap, not a naming issue, stays).

`tools/next.py` `compiler_made()` skips the compiler-made functions listed in `dev/to-addr-lib-*-deleting-dtors.tsv` until their renames land.

## Toolchain

- Visual C++ 2005 SP1 (cl 14.00.50727.762) at `C:\toolchains\msvc8` (`DAO_MSVC8_ROOT` overrides): `VC\` from `WinSDKCompiler-x86.msi` and `SDK\` from `WinSDKBuild-x86.msi` of Microsoft's "Windows SDK for Windows Vista Update (Feb 2007)" ISO (SHA-1 5d28463d...0ae), unpacked with `msiexec /a`, no install. It runs natively and needs the VC 2005 x86 runtime (`winget install Microsoft.VCRedist.2005.x86`). The game's CRT is SP1's plus the KB971090 security update (8.0.50727.4053), in `C:\toolchains\msvc8-kb971090`; PhysX SDK 2.8.1 is in `C:\toolchains\physx281`. Exact versions, downloads, hashes and steps: `docs/toolchain.md`.
- The exe has no Rich header; linker 8.0. Flags `/O2 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR` (`DAO_FLAGS` overrides; /Ob1 since 2026-11-20: the game's expat is built so, and 400 matched files are identical under it), no unit compiled `/GL` (measured 2026-11-24, dev/2026-11-24-gl-subset.md): compiling any of the engine `/GL` breaks per-file matches and recovers none, and every custom register convention or register reliance in the exe is local to one object file: VC8 makes them per file when the callee's body is in the same translation unit (`GRenderer::Cxform::Cxform` matches once `SetIdentity` is defined before it in the same file). So a function set aside as `LTCG:` needs its partner's body in its own source file (neighbouring addresses show the original object), not a whole-program build. A function that matches only under other flags is evidence for a per-unit flag set: note it.
- Python 3.11 with capstone.

## Running agents

Start the first lock-aware driver from the repository root with the desired command-line defaults. For example,

```powershell
python -u tools/drive.py --tiers "luna|flash,terra|hydrogen,sol|neon,astra" --start-layer 1 --haiku-max 0 --cpu-high 95 --cpu-low 85 --backend-parallel "claude=32" --cap-start 16 --cap-max 64 --forever --min 8 --ramp-start 48
```

**Live configuration.** Edit `build/control.json` (or the file selected by `--control`). The driver polls about every two seconds. Keys use CLI spelling without the leading dashes. Underscores also work. Omitted keys return to their launch defaults. An invalid entry keeps its previous value, and a malformed document keeps the previous configuration. The driver logs effective changes and distinct validation errors. Preserve the other overrides when editing the document.

```json
{
  "tiers": "luna|flash,terra|hydrogen|terra@vm,sol|neon,astra",
  "backend-parallel": {"vm": 8, "codex": 32},
  "kind-budgets": {"continue": 30},
  "layer-efforts": {"2": "high"}
}
```

| Area | Live keys and behavior |
| --- | --- |
| Routing | `tiers`, `start-layer`, `haiku-max`, `sonnet-max`, `min`, `max-size`, `retry-penalty`, `requeued-only`, `requeue-skip-haiku`, `refill-seconds`. Commas separate layers and pipes separate peers. A running agent keeps its dispatch settings. A queued layer beyond the new end moves to the last layer. |
| Capacity | `parallel`, `max-parallel`, `backend-parallel`, `cap-start`, `cap-max`, `caps`, `max`, `available`, `cpu-high`, `cpu-low`, `ramp-start`, `ramp-step`, `ramp-seconds`, `limit-hours`, `rate-pause`, `subscription-rate-pause`. Backend names are `claude`, `codex`, `agy`, `gemini-api`, `openai` and `vm`. `caps` sets a current cap, `max` sets its growth ceiling, and a changed `available` list resets the listed cooldowns. Removing a peer or reducing a cap affects future dispatches. |
| Agent settings | `effort`, `kind-efforts`, `layer-efforts`, `kind-budgets`, `layer-budgets`, `deep-retry`, `deep-retries`, `deep-layer`, `deep-effort`, `deep-budget`, `subscription-timeout`, `subscription-parallel`, `subscription-fallback`, `api-key-env`, `keys`, `per-key`. Budgets count checker runs. Kind maps accept `decompile`, `retry`, `continue`, `rename`, `fix-names`, `escalate` and `deep`. Layer map keys are zero-based numbers written as strings. Explicit requeue metadata wins, followed by kind and layer overrides. A tier member's effort suffix takes precedence over the global effort. Only the environment variable **name** belongs in control. |
| Completion and maintenance | `continue-score`, `continue-checks`, `agent-errors`, `systemic`, `systemic-minutes`, `defer`, `breaker-window`, `breaker-rate`, `breaker-pause`, `commit-every`, `push`, `sync-minutes`. Requeues retain their hint and work metadata. Triage records live in `build/triage/`. Use `python tools/triage.py` to review them. The commit guard still handles commits and pushes. |
| Run limits | `count`, `hours`, `budget-usd`, `forever`, `idle-seconds`, `dry-run`, `pause`, `stop`, `handoff`. Pause holds new launches. Stop drains the active agents and exits. Handoff leaves them running for the successor. |

**Replacing the driver after a code change.** From the repository root run `python -u tools/drive.py --takeover`. It requests the old owner's handoff, takes the exclusive role lock, inherits the saved CLI defaults (explicit arguments override them), and adopts the jobs under `build/jobs/active/`. Use the following PowerShell command for an unattended replacement. Separate output files preserve the previous driver's log.

```powershell
$stamp = Get-Date -Format 'yyyyMMdd-HHmmss-fff'
Start-Process -FilePath (Get-Command python).Source -ArgumentList '-u tools/drive.py --takeover' -WorkingDirectory (Get-Location).Path -WindowStyle Hidden -RedirectStandardOutput "build/out/driver-$stamp.log" -RedirectStandardError "build/out/driver-$stamp.err"
```

For a handoff with a gap between drivers, add `"handoff": true` to the control object. The replacement consumes the existing handoff once. Remove the key to arm a later manual handoff. Completed results wait on disk during the gap. Jobs that already filed an attempt can be recovered even if their wrapper exited before publishing its result. A dead worker with no filed attempt goes back on the queue.

**First migration.** The driver that predates the role lock has no per-job records and cannot answer a takeover. At its next planned changeover, drain it once using its existing stop control, remove that stop setting, and start the updated driver with the intended CLI defaults. Subsequent driver replacements use `--takeover`.

Each new agent loads the current `tools/apiworker.py`, project instructions and checker tools. Run one API agent by hand with `python tools/apiworker.py 0x...`. Per-model measurements are in `dev/agent_results.md`.


### Coordinator notes (kept from before the live-settings rewrite)

- **Start it detached** (PowerShell `Start-Process python -WindowStyle Hidden -RedirectStandardOutput build\out\pipeline.log ...`, the same for `consolidate_drive.py cycle`): started from a session's shell, it dies with that terminal (2026-11-21 16:04, a frozen terminal restarted; 38 agents lost). Drain and restart with `scratch/restart_pipeline.ps1`, itself started detached.
- **Layers of peers.** Each step of `--tiers` is a set of interchangeable models on different subscriptions (Claude via `claude -p`, ChatGPT via `codex exec`, Gemini via `agy`). A job runs on whichever member's subscription has quota and room; a give-up moves it to the next layer. New work starts at `--start-layer`; the cheap layer 0 takes only what is sent there.
- **Work metadata.** Every queued function carries `kind` (decompile, retry, continue, rename, escalate), `layer`, `effort`, `budget` (daocheck runs) and `why`: from `drive.py classify()` (complexity and history) or from the requeue (`triage.py requeue <addr> --kind rename --effort low --budget 5 --layer 0 --hint ...`; the sync's and the pipeline's own requeues set them too). The effort reaches every CLI (`claude --effort`, codex `model_reasoning_effort`, agy's model variant).
- **Triage is the coordinator's job.** What the pipeline cannot settle (a give-up at the top tier, an agent that errs or stops without a result twice, a refusal) waits in `build/triage/`. `python tools/triage.py` lists it by reason; read the reports, then fix the cause where it is general (`AGENTS.md`, `docs/compiler_tips.md`, a tool, a name for addr-lib-agent) and `triage.py requeue <addr> --tier ... --hint "..."`, or `drop` what is not a function. Byte-identical attempts blocked by a checker fix: `python tools/recheck.py`.
- **The circuit breaker** pauses new agents for 10 minutes when most recent runs fail: look at `build/driver.jsonl`'s reports for the shared cause.
- **Keys**: `ANTHROPIC_API_KEY`, `_2`, `_3` ... from the gitignored `.env`, in turn; each account caps concurrent requests, hence `--per-key`. A key out of credit leaves the rotation.
- **Commits** are made and pushed by the pipeline every 50 matches through the user's guard (`tools/gitsync.py`); never rewrite history.
- **Cloud VM:** runs its own pipeline on batches (`tools/cloud/batch.py send|collect|status|run`, alarms in `build/vm/alarms.log`, docs/cloud.md). This machine runs Codex (subscription); the VM runs Codex and up to 5 API agents.
- **Phases after the queue:** bottom-up topological header cleanup (`dev/2026-11-25-topological-header-plan.md`: `tools/header_topo.py --poison` Tier 0 -> Tier 8, proven against exe truth + clean reach), then `work: classes` / `work: adopt` against frozen headers, then original-TU consolidation and close set-asides (`dev/consolidation_todo.md`).
