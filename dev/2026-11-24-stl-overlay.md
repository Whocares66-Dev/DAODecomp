# STL overlay: state at hand-over (2026-11-24, WIP)

## Built (all wired, working)
- `tools/stl_members.py`: compiles explicit instantiations of the VC8 containers, finds each member COMDAT in the exe
  (relocations wildcarded), counts call/jmp sites, writes `build/stl-members.json`. Verdicts are noisy: tiny bodies
  (< ~25 bytes) false-match other functions, and its "inlined copy" search misses register variants.
- `tools/stl_outofline.tsv`: the member list (header, regex of the in-class definition line, nth match). Phase A only:
  `vector::~vector`, `list::push_back`, `list::push_front`, `list::insert(iterator, const T&)`.
- `tools/stl_overlay.py`: generates `build/stl-overlay/` (gitignored) from the toolchain headers, adding
  `__declspec(noinline) ` to exactly the listed lines. `--verify` proves nothing else changes (4 tokens, ok).
  `DAO_STL_OVERLAY=off` disables it (A/B measurement only).
- `tools/daocheck.py`: `include_dirs()` puts the overlay first on INCLUDE (generated on first use); used by
  `compile_unit` and `compiler_environment`. `rename.py`/`export_layouts.py` not changed (parse/layout only).
- `tools/stl_measure.py`: `run off|on --sample N --jobs 14`, `diff`; results in `build/stl-measure/`.

## Measurements (phase A list)
- 3,000-file random sample (seed 1, 3,913 functions): off 3,765 match; on: gained 0, lost 9, neither 148.
  (Gains cannot show in src/: those files already match; gains are in the rip's broken files.)
- Rip's 105 'lost match' files, `absorb_file.py --dry-run`: off 0 move, on 15 move.
- Full run of src/ not done.

## The 9 losses and what they show
0x00A540F0 NodeWordTable dtor, 0x0054CB50 / 0x00634F20 / 0x00796940 / 0x0081EEB0 / 0x0086B9A0 ECDynArray Clear/DeleteAll
(`std::vector<T>().swap(*this)` temp), 0x004CAC60 SynchSafeDeleteQueue dtor, 0x007CCAE0 MeleeRings::Clear,
0x00827140. In each the exe has `~vector`'s tail INLINED (original is 4 to 66 bytes larger), the overlay makes it a call.

Correction to T-stl: `~vector` is NOT never inlined. dev/stl-outofline-scripts/pat4.py (register-agnostic tail
`push r; call 0x4136C0; add esp,4; mov [x+4],0 / +8 / +0xC`) finds 180 inlined tails in 175 functions against ~2,447
call sites (about 7% inlined; pat3.py required immediate zero stores and missed `mov [esi+4],ebx`). So the decision is
not categorical per member; what separates the inlined sites from the called ones is unknown (the 175 functions are
mostly tiny, 70 to 73 bytes, e.g. 0x406a60, and some are large).

## Next steps
1. Find what distinguishes inlined from called `~vector` sites (caller size/EH state/temp vs member vs local), using the
   9 lost functions and the 175 exe functions. Same check for `list::push_back` (count inlined `_Insert` shapes).
2. Until a rule exists, either keep `vector::~vector` out of the list and use the per-unit
   `template<> inline __declspec(noinline)` form where needed, or fix the 9 files with an inline explicit
   specialization of the dtor; do not enable the overlay for everyone with these 9 lost (bar: no MATCH lost).
3. Run the full src/ comparison (about 14 min per 3,000 files on this machine) and re-run absorb_file on the 105 files.
4. Extend the list from daocheck diffs (`call X` where we expand a member); engine templates (ECDynArray dtor, mixed
   per compiler_tips) were not touched.
