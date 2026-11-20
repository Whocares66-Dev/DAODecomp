# Agent trials

What each model achieved on the loop in `AGENTS.md`, to choose models and to find what to fix in the tools. Tokens and times are the subagent's totals as the harness reports them.

## Round 1, 2026-11-19 (tools as first written)

| Model | Functions (bytes) | Result | daocheck runs | Tokens | Time |
|---|---|---|---|---|---|
| Haiku | 0x004D1F60 (20), 0x0053DEF0 (50), 0x00451990 (50) | 3 MATCH (the third was blocked by a checker bug in C-name demangling and accepted after the fix) | 9 | 59k | 2.2 min |
| Haiku | 0x00640100 (20), 0x004E4430 (50), 0x005265E0 (50, constructor) | 2 MATCH; the constructor gave up: its bytes matched, but the vftable check failed on weak-external `??_E` (a checker bug) and a class skeleton that left out secondary tables (a packet bug) | 16 | 89k | 3.5 min |
| Sonnet | 0x00456740 (50), 0x00501010 (50), 0x004659E0 (50, SSE) | 3 MATCH | 9 | 44k | 1.4 min |
| Sonnet | 0x004017D0 (511) | gave up, score 467: jump threading and register allocation in a branchy function | 34 | 112k | 6.1 min |

Fixed after round 1: C names lost their leading underscore in the name check. `??_E` weak externals are now followed to `??_G`. Compiler-generated names (quotes, adjustors) are normalised. Class skeletons now cover every vftable and name pure or stub slots after an override. Callees carry their own `ret N`. Float and double constants are printed with their exact values. The diff shows every differing region, and a reference that is not aligned with the original is shown by name, not resolved to garbage. Compiler warnings are shown.

## Round 2, 2026-11-19 (round-1 fixes in; agents claim their own work with next.py)

| Model | Claimed from | Result | daocheck runs | Tokens | Time |
|---|---|---|---|---|---|
| Haiku | `--max 120` | 3 MATCH, 1 give-up (an adjustor thunk: not source code) | 4 | 52k | 2.6 min |
| Haiku | `--max 120` | 2 MATCH, 2 give-ups (adjustor thunks) | 5 | 49k | 2.3 min |
| Haiku | `--min 60 --max 160` | 4 MATCH | 7 | 55k | 2.5 min |
| Sonnet | the round-1 constructor, then `--min 120 --max 300` | 4 MATCH. Three were first recorded as give-ups with 0 bytes differing, blocked by a checker bug: the /GS+EH handler stub's reference was taken as misaligned because the bytes before it belonged to another reference. They were accepted after the fix. | 7 | 86k | 4.2 min |

Leaving out the thunks (next.py no longer offers them), Haiku matched 9 of 9 and Sonnet 4 of 4, in 1 to 3 runs each, at about 13k tokens a function for Haiku and 21k for Sonnet. The packets and tips carry most of it: functions in the same class or with the same method name are shown as examples, and siblings then match on the first run.

Fixed after round 2: next.py skips compiler-generated functions (adjustor thunks, deleting destructors). The handler-stub alignment bug. Packets show matched functions with the same method name. `next.py --release` says what it did.

## Round 3, 2026-11-19 (larger functions)

| Model | Claimed from | Result | daocheck runs | Tokens | Time |
|---|---|---|---|---|---|
| Haiku | `--min 160 --max 400` | 1 MATCH (161 B constructor, 7 runs); 2 give-ups on `fsincos`, which is the game's inline-asm SinCos (now `include/dao_x87.h`; RotateX then matched) | 10 | 102k | 4.6 min |
| Haiku | `--min 160 --max 400` | 0 of 3: stack layout (a missing 4-byte slot), a destructor's vftable order, and RotateZ (fsincos, before the helper existed) | 14 | 121k | 5.8 min |
| Sonnet | `--min 400 --max 1000` | 406 B constructor with six bases: bytes identical, blocked by a name check on a folded `~vector`/`_Tidy` (fixed, accepted). 407 B SaveGame::BuildMetaTemplate gave up at score 292 after 33 runs: a by-value object built in place | 40 | 158k | 8.7 min |

So far: Haiku is reliable up to about 160 bytes and weak above. Sonnet is reliable to about 300 bytes; at 400+ it gets the structure right, and gets stuck on one or two compiler idioms that need a recipe in compiler_tips.md.

## Driver batch 1, 2026-11-20 (tools/drive.py, 6 agents, API key, `--bare`)

86 runs in about 6 minutes: 82 matched, nearly all 8-byte functions (the easiest tier, picked first). Haiku costs $0.003-0.005 per match in 15-25 s; Sonnet escalations cost about $0.06 each. Of the 4 that did not match, 2 had identical bytes and were blocked by an address-library name: `std::operator==` for a thiscall member, since renamed `ECBase::ECString::operator==` by addr-lib-agent. Sonnet had matched those two by faking a `struct std`, which is now forbidden in AGENTS.md; they are held in `build/attempts/held/`. Throughput was about 14 matches a minute with 6 agents, CPU about 25% of 20 cores.

## Machine load, 2026-11-20 (what the CPU goes to, and what was done)

With ~35-60 agents on 20 cores the pipeline was CPU-bound well before the subscriptions' limits. Measured causes, and fixes:

- **Defender** (`New-MpPerformanceRecording`, 60 s): Codex's sandbox log rewritten on every command (1,106 rescans,
  9.7 s), Python's `.pyc` files opened by every new `python` (18,670 checks, 9 s), Codex's command runner (4.6 s),
  PowerShell's modules (2.9 s). Excluded: `C:\project`, `C:\toolchains`, `%USERPROFILE%\.codex\.sandbox`,
  `C:\Python311\Lib`; cl's temporary files now go into the project. Defender went from 15-20% of the machine to ~6%.
- **MCP servers in every Codex agent** (16 `housecarl-mcp`, 1.8 cores): `mcp_servers={}` merges rather than replaces;
  `drive.py` now passes `mcp_servers.<name>.enabled=false` for every server in `~/.codex/config.toml`.
- **The sync** re-checked all ~18,000 files after every upstream commit (~1 hour at ~5 cores), re-tried every twin
  (20 min) and rewrote the exports (10 min) every 10-minute cycle: now only files referencing a changed address
  (`build/out/refs-index.json`), only functions that gained a twin (`twin_adapt.py --fresh`), exports hourly.
- **packet.py** rebuilt its class index from every file whenever one changed (~10 CPU-seconds a packet): now per file.

**Not done yet: process churn.** Every agent step is a new process chain (Codex sandbox setup, command runner, a fresh
PowerShell, usually a fresh Python, often cl.exe), several a second across the pool: like a thread pool that starts a
new thread per task. A fixed pool of long-lived workers would cut it: a resident checker agents send work to (no
Python start and table load per check), and Codex's app-server mode (one long-running Codex instead of a chain per
command). Worth doing if the machine becomes the bottleneck again (the user, 2026-11-20: "let's not worry about that
for now").
