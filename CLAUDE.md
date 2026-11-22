# DAODecomp: project context

A byte-accurate decompilation of Dragon Age: Origins, `DAOrigins.exe` GOG 1.05.13263.0 (the PDB path says `DragonAge.pdb`): C++ that compiles with Visual C++ 2005 SP1 to the same bytes as the original, one function at a time. Modelled on the Fallout: New Vegas decompilation (`C:\modding\fnv_decomp`; its comparer is the base of `tools/coff.py`) and the f3decomp agent workflow (https://f3decomp.com/agents.md). This project is licensed under GPL 3.0; see `LICENSE`.

- **Agents decompiling a function:** `AGENTS.md` is the whole procedure. `docs/compiler_tips.md` is what we know about the compiler.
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
| `src/<Subsystem>/0xADDR_Name.cpp` | matched functions, one a file, each with its own declarations |
| `build/attempts.jsonl` | every finished attempt: model, checks, score, notes |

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
- The exe has no Rich header; linker 8.0. Flags `/O2 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR` (`DAO_FLAGS` overrides; /Ob1 since 2026-11-20: the game's expat is built so, and 400 matched files are identical under it), compiled `/GL` and linked `/LTCG`: confirmed 2026-11-20 by test (`scratch/gltest`): LTCG gives free functions custom register conventions, the pattern addr-lib-agent found in the exe. Most functions compile the same with or without /GL, which is why per-file matching works; those under a custom convention (`LTCG:` give-ups, triaged) need the whole-program build at the end. A function that matches only under other flags is evidence for a per-unit flag set: note it.
- Python 3.11 with capstone.

## Running agents

The pipeline, as run since 2026-11-19 (API credit spent; subscriptions only):

    python tools/drive.py --tiers "luna|flash,terra|hydrogen,sol|neon,astra" --start-layer 1 --haiku-max 0 --cpu-high 95 --cpu-low 85
        --backend-parallel "claude=32" --cap-start 16 --cap-max 64 --forever --min 8 --ramp-start 48

- **Start it detached** (PowerShell `Start-Process python -WindowStyle Hidden -RedirectStandardOutput build\out\pipeline.log ...`, the same for `consolidate_drive.py cycle`): started from a session's shell, it dies with that terminal (2026-11-21 16:04, a frozen terminal restarted; 38 agents lost). Drain and restart with `scratch/restart_pipeline.ps1`, itself started detached.
- **Layers of peers.** Each step of `--tiers` is a set of interchangeable models on different subscriptions (Claude via `claude -p`, ChatGPT via `codex exec`, Gemini via `agy`). A job runs on whichever member's subscription has quota and room; a give-up moves it to the next layer. New work starts at `--start-layer`; the cheap layer 0 takes only what is sent there.
- **Work metadata.** Every queued function carries `kind` (decompile, retry, continue, rename, escalate), `layer`, `effort`, `budget` (daocheck runs) and `why`: from `drive.py classify()` (complexity and history) or from the requeue (`triage.py requeue <addr> --kind rename --effort low --budget 5 --layer 0 --hint ...`; the sync's and the pipeline's own requeues set them too). The effort reaches every CLI (`claude --effort`, codex `model_reasoning_effort`, agy's model variant).
- **One scaler for every subscription.** Caps start at `--cap-start` and grow by `--ramp-step` while work waits, up to `--backend-parallel`/`--cap-max`. A rate limit sets the cap back one step as a learned ceiling (`build/out/caps.json`); a spent quota sets the subscription aside until the reset its own message names, then it rejoins by itself. `build/control.json` overrides live: `{"caps": {"codex": 48}}`, `{"available": ["agy"]}`, `{"parallel": N}`, `{"pause": true}`, `{"stop": true}`.

Its head says everything; the points a coordinator needs:

- **Triage is the coordinator's job.** What the pipeline cannot settle (a give-up at the top tier, an agent that errs or stops without a result twice, a refusal) waits in `build/triage/`. `python tools/triage.py` lists it by reason; read the reports, then fix the cause where it is general (`AGENTS.md`, `docs/compiler_tips.md`, a tool, a name for addr-lib-agent) and `triage.py requeue <addr> --tier ... --hint "..."`, or `drop` what is not a function. Byte-identical attempts blocked by a checker fix: `python tools/recheck.py`.
- **Steer it live** with `build/control.json`: `{"parallel": N}`, `{"pause": true}`, `{"stop": true}`. Edits to `AGENTS.md`, `docs/`, `tools/apiworker.py` and the check tools reach the next agent without a restart.
- **The circuit breaker** pauses new agents for 10 minutes when most recent runs fail: look at `build/driver.jsonl`'s reports for the shared cause.
- **Keys**: `ANTHROPIC_API_KEY`, `_2`, `_3` ... from the gitignored `.env`, in turn; each account caps concurrent requests, hence `--per-key`. A key out of credit leaves the rotation.
- **Commits** are made and pushed by the pipeline every 50 matches through the user's guard (`tools/gitsync.py`); never rewrite history.

`tools/apiworker.py` is one agent (a Messages API loop with tools pinned to its function); `python tools/apiworker.py 0x...` runs one by hand. Measured costs and rates: `docs/agent_results.md`.
