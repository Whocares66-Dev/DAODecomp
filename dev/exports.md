# Exports for addr-lib-agent (`dev/`)

`dev/` is where this project leaves files for addr-lib-agent (DAOAddressLibrary), which reads them from disk. They are
outputs, so git keeps only the methods: this page and the tools. Each file can be rebuilt, without a model, from `src/`,
the exe and the pipeline's local state (`build/`). The exception is the one list a tool reads as input, below.

## Rebuilt by a tool

| File | What | How |
|---|---|---|
| `proven-definitions.tsv` | exact definition lines of matched functions (method signatures) | `python tools/export_proven.py`; also every sync (`tools/sync_upstream.py`) |
| `proven-callees.tsv` | functions matched code calls that are not matched yet, with the declarations used | `python tools/export_proven.py` |
| `proven-layouts.tsv` | member offset/type/name per class, role own > base-of-matched > used | `python tools/export_layouts.py` |
| `proven-class-sizes.tsv` | class sizes the matched code proves | `python tools/export_layouts.py` |
| `member-type-decisions.tsv`, `member-type-undecided.tsv` | member types settled (or not) across files | `python tools/member_types.py` (state in `build/member_types/`) |
| `proven-stl-element-types.tsv`, `stl-bytes-match-name-disagrees.tsv` | STL instantiations proven by bytes; matches whose bytes disagree with the library's name | `python tools/stl_bruteforce.py` |
| `stl-element-classes.tsv` | element classes of unmatched STL functions, with sizes and inline special members | `python tools/export_stl_elements.py` |
| `proposed-names.tsv` | names agents propose for unnamed functions they matched, with evidence (`PROPOSE:` in their notes) | `python tools/export_proposals.py` |
| `upcoming-queue.tsv`, `deferred-functions.tsv` | the order the queue takes open functions in; what it defers and why | every sync (`tools/sync_upstream.py`) |

## Kept in git: a tool input

- `to-addr-lib-2026-11-20-deleting-dtors.tsv`: compiler-made deleting destructors sent for renaming. `tools/next.py`
  `compiler_made()` skips these until the renames land (see CLAUDE.md, "Naming inconsistencies").

## One-off lists (`to-addr-lib-<date>-*.tsv`, `udk-gfx-names.tsv`)

These are messages: a coordinator's checked findings, sent once with a cross-session message that says what they are.
They stay local. The method behind each is in the message and in CLAUDE.md ("Naming inconsistencies": check a claim
in the exe before sending it). `udk-gfx-names.tsv` holds the `Class::member` strings in the Scaleform tool exes of
UDK 2010-05/2010-08 (GFx 3.2.82 / 3.3.85, archive.org), compared with DAOrigins.exe's strings. Those are candidate
names only. The leaked Scaleform source repositories on GitHub are not used.
