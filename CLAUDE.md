# DAODecomp: project context

A byte-accurate decompilation of Dragon Age: Origins, `DAOrigins.exe` GOG 1.05.13263.0 (the PDB path says `DragonAge.pdb`): C++ that compiles with Visual C++ 2005 SP1 to the same bytes as the original, one function at a time. Modelled on the Fallout: New Vegas decompilation (`C:\modding\fnv_decomp`, CC0; its comparer is the base of `tools/coff.py`) and the f3decomp agent workflow (https://f3decomp.com/agents.md).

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
| `tools/drive.py` | run N agents in parallel over the claim queue (see "Running agents") |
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

## Toolchain

- Visual C++ 2005 SP1 (cl 14.00.50727.762) at `C:\toolchains\msvc8` (`DAO_MSVC8_ROOT` overrides): `VC\` from `WinSDKCompiler-x86.msi` and `SDK\` from `WinSDKBuild-x86.msi` of Microsoft's "Windows SDK for Windows Vista Update (Feb 2007)" ISO (SHA-1 5d28463d...0ae), unpacked with `msiexec /a`, no install. It runs natively and needs the VC 2005 x86 runtime (`winget install Microsoft.VCRedist.2005.x86`).
- The exe has no Rich header; linker 8.0. Flags `/O2 /Oy /GS /EHsc /Gy /GF /MT /GR` matched the first trials (`DAO_FLAGS` overrides). A function that matches only under other flags is evidence for a per-unit flag set: note it.
- Python 3.11 with capstone.

## Running agents

`python tools/drive.py --parallel N [--budget-usd X | --count N | --hours H]` keeps N headless Claude Code agents busy, one function each: Haiku up to 160 bytes, Sonnet up to 400, and Haiku's give-ups escalated once to Sonnet. Its head lists every option. Each run is logged to `build/driver.jsonl` (result, cost, tokens, the agent's report). Read the reports' tool problems and tips after a batch: that is how the tools and `docs/compiler_tips.md` improve.

Auth: `ANTHROPIC_API_KEY` from the environment or from the gitignored `.env` (agents then run `claude --bare`, billed to the key); `--no-api-key` uses the logged-in account. The key is never logged or committed.

Measured costs and success rates by size and model: `docs/agent_results.md`.
