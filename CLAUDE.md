# DAODecomp — Claude Code Entry Point

See **`AGENTS.md`** for general project rules, repo map, toolchain, and verification commands (Windows `core.symlinks=false`, so `CLAUDE.md` delegates directly to `AGENTS.md` rather than duplicating it).

- **Decompiling a function:** read **`docs/DECOMP_AGENT.md`** and **`docs/compiler_tips.md`**.
- **Consolidating / link-fixing / auditing:** follow the Standards & Key Tools sections in **`AGENTS.md`**.
- **Editing `tools/*.py` while workers run:** always syntax-check (`ast.parse`) and test on a known file before replacing a live tool script.
