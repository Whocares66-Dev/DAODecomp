# Parallel Agent Orchestration Playbook

Clear, battle-tested lessons from orchestrating 30+ parallel agent waves across thousands of functions in `DAODecomp`.

---

## 1. Choose the Right Isolation Boundary

| Task Type | Workspace Pattern | Why |
|---|---|---|
| **Single-function decompilation** (20–24 workers) | Shared checkout; each worker writes **only** to `scratch/<ADDR>/` | Zero git worktree overhead; workers test header changes via `scratch/<ADDR>/include/` + `tools/job_daocheck.py` and emit `scratch/<ADDR>/header_needed.patch`. |
| **Multi-file edits** (consolidation, enum cleanup, naming sync, link fixes) | Dedicated `git worktree add` per worker; export unified patches (`git diff`) | Workers edit `include/` and `src/` freely with zero cross-worker conflicts; coordinator audits and applies patches cleanly onto the main branch. |

- **Never let parallel workers edit shared `include/` or `src/` directly**, and **never let them run `tools/accept.py`** — the coordinator integrates all results atomically.
- Always clean up worktrees after exporting patches (`git worktree remove --force <path>` + `git worktree prune`).

---

## 2. Model Routing & Concurrency Limits

Match model capability to task difficulty to avoid wasting top-tier quota on mechanical work:

- **Heavy decompilation (20–24 concurrent):** Top-tier reasoning models (`claude opus --effort high` → fallback `agy claude-opus-5-5-high` → fallback `codex exec -m gpt-6.2-astra`).
- **Stalled ultra-close closers (`<= 6` concurrent):** Native `invoke_subagent` (`Model: "inherit"`, Neon) on functions stuck at `<= 15B` after another model plateaued. Keeping concurrency at `<= 6` avoids HTTP 429 rate-limit bursts.
- **Consolidation, naming sync, enum/magic-constant cleanup, link fixes (`8 sonnet + 12–16 sol`):** Never spend Opus or Neon capacity on mechanical refactors.

---

## 3. Runner Design & Stopping Rules

- **Prefer simple single-shot runners over forced blind resume loops.** A clean single-shot worker with an external timeout (e.g., 30 min) avoids burning turns re-prompting genuinely plateaued targets.
- **Never put guessed time budgets in prompts.** Models cannot read a wall clock and routinely stop after 5–8 minutes assuming their "~30 minutes" elapsed. State the stopping rule purely by progress:
  > Keep going while **(1) distinct hypotheses/mechanisms remain** AND **(2) the score is still making reasonable progress**. Time limits are enforced externally by the harness.
- **Watch for early exits on `gpt-6.2-astra`.** If an Astra worker terminates early while still making score progress or leaving untried mechanisms, resume its session (`codex exec resume <session_id>`) rather than discarding its context.
- **Avoid false-positive capacity fallbacks:** Check `CAPACITY_RX` (429/529/quota/rate-limit) **only** when the subprocess exits non-zero (`rc != 0`), never on a successful log that happens to mention the word "capacity" or "limit".
- **Use PowerShell or Python to invoke `cl.exe` / tools — never Git Bash**, which mangles `/O2`-style flags into paths.
- **Note `job_daocheck.py` flag order:** `--full` must come *after* the file path (`python tools/job_daocheck.py scratch/<ADDR>/candidate.cpp --full`).

---

## 4. Preserve Every Wave's Unfinished Work

Large functions (2–11 KB) often take 2–3 waves to crack. Always run a post-wave preservation pass (`scratch/preserve_wave.py <wave>`) immediately after each wave completes so every worker's:
- `best.cpp` and `best.json` (verified lowest diff/score),
- `fulltu.cpp` (owning-TU match copy),
- `header_needed.patch` and `scratch/<ADDR>/include/`, and
- `notes.md` (score trajectory + ruled-out mechanisms)

are preserved for the next wave or a different model family.

---

## 5. Atomic Integration Gate (Coordinator Checklist)

Before committing any integrated wave:
1. Audit every match for clean, idiomatic C++ (zero stand-ins, zero hacks, zero PII/secrets, zero DLC keys).
2. Verify matches inside their **owning `src/` TU** (not just standalone `candidate.cpp`) with `0` diffs across all sibling functions.
3. Format modified C++ files with Microsoft `clang-format --style=file`.
4. Run `python tools/lint.py --strict` (`0` hard violations, `0` consolidated stand-ins, `0` header stand-ins).
5. If `DAOAddressLibrary` was updated (only after verifying directly against `DAOrigins.exe`), run `python C:\project\DAOAddressLibrary\tools\addrlib.py kept` (`0 changed`).
6. Run the full plain build and link (`tools/link/build_objs.py --set plain` + `tools/link/measure_link.py plain`) and confirm `0` failed builds and non-regressing `identical`/`differs`/`unresolved`/`duplicates`.
7. Stage explicit paths (`git add include/... src/...`) — never `git add .`.
