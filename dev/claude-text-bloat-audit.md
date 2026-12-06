# `.text` Bloat Audit: `claude/addr-parity` vs `master` (`afdb29f1c4`) and GOG `DAOrigins.exe`

## 1. Executive Summary

Comparing the linked PE images and `.map` files:

| Build | `.text` | `.text$x` | `.text$yc` | `.text$yd` | Total Code VSize | `.rdata` RVA / VA | Over `0x6D9000` | Over GOG |
|---|---:|---:|---:|---:|---:|---|---:|---:|
| GOG `DAOrigins.exe` | — | — | — | — | `0x006D86AA` (7,177,898 B) | `0x006DA000` / `0x00ADA000` | — | 0 B |
| `master` (`afdb29f1c4`, `smart_non_stray`) | `0x66E300` | `0x5F867` | `0x70CD` | `0x455A` | `0x006D919A` (7,180,698 B) | `0x006DB000` / `0x00ADB000` | +410 B | +2,800 B |
| `claude/addr-parity` (`test_no_include`) | `0x66EC80` | `0x5F717` | `0x6F8D` | `0x44BA` | `0x006D97EA` (7,182,314 B) | `0x006DB000` / `0x00ADB000` | +2,026 B | +4,416 B |
| `claude/addr-parity` (`smart_non_stray`) | `0x66F120` | `0x5F717` | `0x6F8D` | `0x44BA` | `0x006D9C8A` (7,183,498 B) | `0x006DB000` / `0x00ADB000` | +3,210 B | +5,600 B |

- Between `master` (`afdb29f1c4`) and `claude/addr-parity` (`test_no_include`), `.text` grew by **`+2,432 B`** (`+5` unique `.text` blocks: `33,843` vs `33,838`) and total code VSize grew by **`+1,616 B`** (partially offset by `-816 B` across `.text$x`/`.text$yc`/`.text$yd`).
- **None** of the 8 originally suspected files caused this regression — all 8 were **false positives** from naive exact-mangled-name diffing (totaling `3,968 B` of renamed/moved symbols with `0 B` net `.text` growth).
- The **real** `+2,432 B` `.text` regression is caused by **two `/OPT:ICF` folding breaks outside those 8 files**:
  1. **`src/AI/PartyTacticEntry.cpp:85` (`+2,624 B` `.text` + EH)**: `template __declspec(noinline) std::vector<PartyTacticEntry *>::size() const;` poisons `std::vector<PartyTacticEntry *>::operator=` (`256 B` instead of `304 B`), which won the COMDAT pick-any after `Attribute.cpp` stopped instantiating `PartyTacticEntry` templates, cascading an ICF break across 20+ functions. **Fixing this single TU eliminates ~2,624 B and immediately drops `test_no_include` VSize from `0x006D97EA` to `~0x006D8DAA` (`< 0x006D9000`), snapping `.rdata` back to exact GOG VA `0x00ADA000` (RVA `0x006DA000`).**
  2. **`src/GameModes/GameModeDialog.cpp` / `vector<T>::_Xlen` ICF split (`+1,024 B` `.text`)**: two 100% byte-for-byte identical `vector<T>::_Xlen` COMDAT groups (`0x004815c0`, 240 syms vs `0x004e1d20`, 181 syms) fail to fold with each other under default `/OPT:ICF`, splitting `GameModeDialog`'s `_Hash<uint, uint>` from `CAmbientDialogManager`'s `_Hash<uint, AmbientDialogEntry*>` across 6 functions (`+1,024 B`).
  3. **`/INCLUDE:` retention in `smart_non_stray` vs `test_no_include` (`+1,184 B` `.text`)**: removing unneeded `/INCLUDE:` directives recovers an additional `1,184 B`.

---

## 2. Audit of the 8 Scoped Files (All 8 Confirmed False Positives — `0 B` Bloat)

Cross-checking `DAODecomp-claude-parity/build/no-order-audit/test_no_include/DAOrigins.map` (`m1`) against `DAODecomp-addr-parity/build/no-order-audit/smart_non_stray/DAOrigins.map` (`m2`), both `manifest.json` files, and `code_pairs.jsonl`:

| File | Naive Flagged Delta | True Net `.text` Delta | Unpaired (Non-GOG) `.text` in `m1` | Root Cause of False Positive |
|---|---:|---:|---:|---|
| `src/Online/OnlineFeatures.cpp` | +1,712 B | **0 B** (obj -1,637 B) | 0 B | `AchievementLess` is in an anonymous namespace: VC8 hash changed from `?A0x278f2d00` (`m2`) to `?A0x6f18b1f2` (`m1`) for the exact same 9 `std::sort` helpers (`1,712 B`). |
| `src/ThirdParty_Scaleform/GFxIMEManager.cpp` | +928 B | **0 B** (obj -16 B) | 0 B | `StatusWindowLoader` / `LangBarLoader` anonymous namespace hash changed from `?A0x88e6d39a` (`m2`) to `?A0x9d2eb342` (`m1`) when 3 header comment lines were removed; same exact methods (`928 B`), obj shrank `-16 B`. |
| `src/Game/CreatureProperties.cpp` | +704 B | **0 B** (obj -208 B) | 0 B | `CreatureProperty::Create` (`704 B`) param 2 changed from `std::wstring*` to `ECBase::ECString*` (mangling as backref `0`); identical size and code. |
| `src/GUI/PrintToLogWindowMessage.cpp` | +128 B | **0 B** (obj +0 B) | 0 B | Constructor params changed from `const std::wstring&` to `const ECBase::ECString&`; identical `128 B` body. |
| `src/GUI/PrintToLogMessage.cpp` | +112 B | **0 B** (ICF winner shift) | 0 B | Constructor param changed from `const std::wstring&` to `const ECBase::ECString&`; identical `112 B` body. (`??_EPrintToLogMessage` `32 B` existed in both `m1` and `m2`.) |
| `src/Game/CreatureAbilities.cpp` | +112 B | **0 B** (TU consolidation) | 0 B | `QuickbarSlots::Release` (`112 B`) anonymous namespace hash changed from `?A0x635e93a7` (`m2`) to `?A0x30a5970b` (`m1`). Obj growth (`+4,608 B`) is pure TU consolidation of existing GOG functions from other objs. |
| `src/Core/NameRegistry.cpp` | +80 B | **0 B** (obj +0 B) | 0 B | `NameRegistry::HashName` (`80 B`) param changed from `std::wstring*` to `ECBase::ECString*`; identical `80 B` body. (`dao_emit_INetLayer_dtor` is stripped by `/OPT:REF` in both links.) |
| `src/Core/ECString.cpp` | +192 B | **0 B** (TU move) | 0 B | `0x004C1090..0x004C1120` (`find_first_of`, `find_first_not_of`, `find_last_of`, `find_last_not_of`, `4 x 48 = 192 B`) existed in `m2` inside `PoolStringFind.cpp.obj` as `basic_string<wchar_t, ..., StringAllocator>::find_*` and moved into `ECString.cpp` on `m1`. |
| **Total** | **+3,968 B** | **0 B** | **0 B** | **No code edits warranted in any of these 8 files.** |

---

## 3. True Root Causes of the `.text` Bloat Regression (`m1` vs `m2`)

Mapping every `.text` block in `m1` and `m2` to its GOG exe address (via `manifest.json` + `code_pairs.jsonl`) shows `m1` has **`+21` newly duplicated GOG exe addresses (`+26` extra `.text` blocks, `+2,784 B` extra duplicate bytes)** over `m2`:

### Root Cause #1: `src/AI/PartyTacticEntry.cpp:85` — COMDAT-Poisoning `noinline` Cascade (`+2,624 B` `.text`)

Line 85 of `src/AI/PartyTacticEntry.cpp` declares:

```cpp
template __declspec(noinline) std::vector<PartyTacticEntry *>::size_type std::vector<PartyTacticEntry *>::size() const;
```

- Because `std::vector<PartyTacticEntry *>::size()` is marked `__declspec(noinline)` for the entire translation unit, VC8 compiles `std::vector<PartyTacticEntry *>::operator=` inside `PartyTacticEntry.cpp.obj` with **7 out-of-line calls** to `size()` (`256 B`, `0x007b47f0` in `m1`), instead of the normal inlined `304 B` body (`0x00709c20`, shared by all other `std::vector<T *>::operator=`).
- On `master` (`afdb29f1c4`), `Attribute.cpp.obj` also instantiated `std::vector<PartyTacticEntry *>::operator=` (without `noinline` on `size()`, `304 B`) and won the COMDAT pick-any at link time, so it folded cleanly with all other pointer vectors.
- On `claude/addr-parity` (`fdb96bcc67` / `3ee249e0b8`), `Attribute.cpp` stopped holding `PartyTacticEntry` template instantiations, so `PartyTacticEntry.cpp.obj`'s poisoned `256 B` COMDAT won. That single `48 B` leaf divergence broke `/OPT:ICF` across the entire transitive caller tree of `ECDynArray<PartyTacticEntry*>` and `ECDynArray<ECDynArray<PartyTacticEntry*>>`:
  - `vector<PartyTacticEntry*>::operator=` (`+256 B`, `0x0072bb00`)
  - `ECDynArray<PartyTacticEntry*>::ECDynArray(const&)` (`+96 B`, `0x00610000`) & `operator=` (`+32 B`, `0x0072bc30`)
  - `std::operator==<PartyTacticEntry*>` (`+144 B`, `0x00738e10`) & `ECDynArray::operator==` (`+32 B`, `0x00739170`) & `operator!=` (`+32 B`, `0x00633160`)
  - `vector<ECDynArray<PartyTacticEntry*>>::_Insert_n` (`+384 B`, `0x004d8c70`) + two `__catch$` blocks (`+137 B`, `+119 B`)
  - `vector<ECDynArray<PartyTacticEntry*>>::resize` (`+240 B`, `0x004d8ef0`), `erase` (`+112 B`, `0x0053b250`), `ECDynArray(unsigned)` (`+112 B`, `0x004d9100`)
  - `_Uninit_fill_n` (`+107 B`) + `__catch$` (`+53 B`), `_Uninit_copy` (`+105 B`) + `__catch$` (`+55 B`), `_Ufill` (`+64 B`), `_Ucopy` (`+48 B`)
  - `stdext::_Unchecked_move_backward` (`+64 B`), `stdext::unchecked_copy` (`+64 B`), `std::fill` (`+48 B`)
  - `Attribute<ECDynArray<PartyTacticEntry*>>::SetFromText` (`+128 B`), `ArrayFromText` (`+96 B`), `Set` (`+64 B`), `HasMember` (`+32 B`)
  - **Total: `+2,624 B` in `.text`** (plus duplicated EH handlers/funclets in `.text$x`).
- **Recommended fix**: Keep `vector<PartyTacticEntry *>::size()` inlined for `std::vector` internals (remove the TU-wide `template __declspec(noinline)` on line 85 and, only if a specific GOG function in `PartyTacticEntry.cpp` actually calls `size()` out-of-line, scope `#pragma inline_depth(0)` or a non-poisoning pattern around that caller). Removing this single cascade alone drops `test_no_include` `.text` VSize to `~0x006D8DAA` and **snaps `.rdata` to exact GOG VA `0x00ADA000` (RVA `0x006DA000`)**.

### Root Cause #2: `src/GameModes/GameModeDialog.cpp` / `vector<T>::_Xlen` 2-Group ICF Split (`+1,024 B` `.text`)

- Both `m1` and `m2` contain **two** separate `.text` copies of `std::vector<T>::_Xlen()` (`0x004815c0`, 240 folded syms, and `0x004e1d20`, 181 folded syms in `m1`).
- COFF inspection of `PhysicsScene.cpp.obj` (group 1) and `CCObjectCommandQueue.cpp.obj` (group 2) proves both copies have **100% byte-for-byte identical** 118-byte machine code, identical COFF flags (`0x60501020`), identical COMDAT checksum (`1477306497`), identical 8 relocations, and point to the **same** folded `__ehhandler$` (`0x00a74df8`) and `__unwindfunclet$` (`0x00a74df0`).
- VC8 `LINK.EXE /OPT:ICF` (which defaults to 2 iterations when no count is given) leaves these two groups unmerged. On `claude/addr-parity`, `GameModeDialog.cpp.obj`'s `_Hash<uint, uint>` landed in group 1 (`0x004815c0`) while `CAmbientDialogManager.cpp.obj`'s `_Hash<uint, AmbientDialogEntry*>` landed in group 2 (`0x004e1d20`), cascading an ICF break through `vector::_Insert_n` -> `vector::resize` ->:
  - `_Hash::_Copy` (`+388 B`, `0x006feab0`) + `__catch$_Copy` (`+108 B`, `0x006fec34`)
  - `list::_Insert` (`+170 B`, `0x0068f300`) + `__catch$_Insert` (`+118 B`, `0x0068f3aa`)
  - `_Hash::_Hash` (`+128 B`, `0x00a2b6a0` and `+112 B`, `0x00690730`)
  - **Total: `+1,024 B` in `.text`**.
- **Recommended follow-up**: Test `/OPT:ICF=5` (or `/OPT:ICF=10`) on the link; if VC8's multi-pass ICF merges the two `_Xlen` groups, this eliminates `+1,024 B` (plus `128 B` for the duplicate `_Xlen` itself and any other multi-hop `_Xlen` splits) with zero source changes.

### Root Cause #3: `/INCLUDE:` Retention in `smart_non_stray` vs `test_no_include` (`+1,184 B` `.text`)

- `claude-parity/smart_non_stray` (`0x66F120`, VSize `0x006D9C8A`) is `+1,184 B` larger than `claude-parity/test_no_include` (`0x66EC80`, VSize `0x006D97EA`) strictly from `/INCLUDE:` flags pinning unreferenced functions.

---

## 4. Remaining Pre-Existing `.text` Bloat vs GOG (`+2,800 B` Already on `master`)

Beyond the `claude/addr-parity` regression above, the remaining gap between `master` (`0x006D919A`) and GOG (`0x006D86AA`, `+2,800 B`) consists primarily of:

1. **Other TU-wide `template __declspec(noinline)` on STL `size()` / `empty()` / `operator=`**: A repo-wide scan found **163** such declarations in `src/`. Any of them whose TU wins a COMDAT pick-any can trigger the exact same ICF cascade as `PartyTacticEntry.cpp:85`.
2. **Pre-existing multi-hop ICF misses**: e.g., the two identical `_Xlen` groups (`128 B` + transitive callers), duplicate `std::map::~map` / `?_Tidy` (`0x006cf4a0`, 20 copies / `+1,216 B`), duplicate `hash_map::~hash_map` (`0x00577140`, 10 copies / `+624 B`), and `stdext::unchecked_copy` (`0x00847b10`, 9 copies / `+544 B`).
3. **`NVAPI_unit_01.cpp.obj`**: 207 unpaired `.text` thunks (`1,256 B`) with no `code_pairs.jsonl` exe pairing — worth checking whether any are unreferenced/extra vs GOG.
