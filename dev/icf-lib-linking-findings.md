# VC8 `link.exe` `/OPT:ICF` Keeper Shuffle, Static `.lib` Archiving & `.rdata`/`.data` Shift Analysis

All measurements below were run against GOG `DAOrigins.exe` (`1.05.13263.0`) using the precompiled plain `.obj` files in `C:\project\DAODecomp-claude-parity\build\link\plain\objs` (read-only) with VC8 SP1 `link.exe` / `lib.exe` — **zero `/ORDER`, zero `/INCLUDE`, zero `/FORCE`, zero COFF rewriting**.

---

## Executive Summary

1. **Q1 (Static `.lib` Archives vs Loose `.obj`s):** Packing engine/third-party subsystems into real VC8 `.lib` archives via `lib.exe` **does NOT fix or stabilize `/OPT:ICF` keeper selection** (`keeper == earliest_obj` stays **31.8%–36.1%**, `keeper_in_gog_ann_src` stays **31.1%–34.6%** across all 10 `.lib` and loose strategies) and **degrades `.obj` order (`in_order` drops from `19,440` to `5,686–8,203`)** because `link.exe` pulls archive members in transitive symbol-demand order rather than archive member order. However, `.lib` demand-loading cleanly drops **35–38 synthetic COMDAT-only split `.obj`s** (including `MemberFunctionMessageHandler.cpp.obj`, `43,624 B` of `.data`) with `0` lost annotated functions (`24,631/24,631`), shrinks `.text` bloat from `+1,664 B` to **`+256 B`** (GOG-ordered subsystem `.lib`s), and snaps `.rdata` page `#5` (`0x005000..0x006000`, `1,875` non-zero B of `EclipseGame_Main.cpp.obj`) to **4,096/4,096 identical bytes**.
2. **Q2 (Exact VC8 `link.exe` `/OPT:ICF` Mechanism — Disassembled):**
   - `link.exe`'s ICF driver (`0x00455830..0x00455991`) runs 3 call-graph hash propagation rounds (`0x00453FD0`), then sorts each entire section bucket via `MSVCR80.dll!qsort` (`0x004558E2`) using comparator `0x004538A0` — which compares `(ref_flag, hdr+0x11, cReloc, cbRawData, hdr+8, hash)` and returns **`0` on ties with ZERO tie-breaker**. The post-`qsort` first element (`rgpcon[run_start]`) becomes the keeper (`0x00455730`). Swapping just two CRT `.obj`s at position `#1200/#1201` flips **`58 / 1,433 (4.0%)`** of cross-`.obj` ICF keepers globally; packing 5 third-party subsystems into `.lib`s flips **`884 / 1,413 (62.6%)`**.
   - **Major discovery on `/OPT:ICF=N`:** `/OPT:ICF`, `/OPT:ICF=1`, `/OPT:ICF=2`, `/OPT:ICF=5`, `/OPT:ICF=10`, and `/OPT:ICF,10` all produce **0 bytes differ in `.text`** (`7,179,562 B`, `ICF total savings: 1,547,390 B`). The 18 `+2,431 B` split groups (`_Xlen`, `_Incsize`, `ChunkTile` vs `ObjectNodeVFXMesh`, `GdaTables` vs `MoviePlayerInternal`) are **NOT 2-pass ICF misses** — they are **`/DEBUG` + mixed `/Z7` (Bucket B, `413` objs with `.debug$T` + associative `.debug$S`) vs non-`/Z7` (Bucket A, `803` objs with `.debug$F`)** rejected by `FIdenticalCon` (`0x00455344: cmp edx, [ecx+4]`). Removing `/DEBUG` folds both `_Xlen` copies immediately (`-88,352 B` `.text`, `icf_groups` `3,054 -> 3,779`), confirming GOG linked with `/DEBUG` and mixed debug-info buckets.
3. **Q3 (Why `.rdata` Matches Only `43,032 B` [6.85%] Non-Zero & `.data` Only `5,122 B` [3.44%] Non-Zero):**
   - **40.3%** (`253,511 / 628,425 B`) of GOG's non-zero `.rdata` consists of **32-bit relocated VA pointers** (only `6.59%` matched because any `.text`/`.rdata` shift breaks pointer bytes).
   - No single global shift (e.g., `+352 B` -> `40,648 B` nz; `+480 B` -> `42,928 B` nz) aligns `.rdata` because intra-TU `/GF` string-pool ownership, dumped data-only `none_objs` (`keys.cpp.obj` `-444 KB` + 25 `*Constants`), unextracted library members (`tinyxmlerror` `-431 KB`, `NXU_tinyxmlerror` `-430 KB`, `dxguid` `-124 KB`, `LIBCMT:atan_table` `-75 KB`), and `.CRT$XCU` (`-380 B` deficit) produce swings from `-444 KB` to `+255 KB`.
   - In `.data(init)`, **one synthetic `.obj` (`MemberFunctionMessageHandler.cpp.obj`, `43,624 B` = `23.7%` of initialized `.data`)** placed at `.obj` #115 pushes every downstream `.obj` by **`-41 KB` to `-43 KB`**, while `.data` as a whole is shifted `-0x1000` early (`0x00BEF000` vs `0x00BF0000`) because `.rdata` is `-592 B` short of the `0x115000` page boundary.
4. **Q4 (Clean Tooling Improvements):** Upgraded `tools/link/exe_accuracy.py` (additive backward-compatible non-zero byte counts and matched 4 KB page counts) and `tools/link/no_order_audit.py` (added opt-in zero-hack `static_libs` strategy via VC8 `lib.exe`, stripped `lib:` member prefixes in `analyze_leading_comdats`, and added non-zero accuracy + 4 KB page columns).

---

## Q1: Static `.lib` Archives vs Loose `.obj`s

All runs use identical flags (`/SUBSYSTEM:WINDOWS,4.00 /MACHINE:X86 /STACK:1048576,4096 /HEAP:1048576,4096 /OPT:REF /OPT:ICF /LARGEADDRESSAWARE /FIXED:NO /INCREMENTAL:NO /DEBUG`) and zero `/ORDER`, `/INCLUDE`, `/FORCE`. The 8 Main `.obj`s (`DAThreadManager`, `EclipseGame_Main`, `IPlatform`, `PlatformWin32`, `WinMain`, `ECFileAccess`, `SmartDataIAttributeDtor`, `AttributeLinkDefs`) stay loose; non-Main `.obj`s are archived via `C:\toolchains\msvc8\VC\bin\lib.exe`.

| Experiment | Total Raw (`8,696,498 B`) | Total Non-Zero (`7,160,988 B`) | 4 KB Pages (`2,125`) | `.text` Delta | `.rdata` Delta | `.data` Delta | Ann Exact (`24,631`) | Prefix (End VA) | `in_order` | `runs>=16` | Cross-`.obj` ICF | Keeper == Earliest | Keeper in GOG Ann Src |
|---|---:|---:|---:|---:|---:|---:|---:|---|---:|---:|---:|---:|---:|
| **Baseline (`smart_non_stray_16k`, loose)** | **842,857 (9.692%)** | **206,402 (2.882%)** | 45 | +1,664 | -592 | -3,944 | **17** | **6** (`0x401740`) | 19,440 | 5,964 | 1,454 | 35.8% | 33.5% |
| `exp5`: loose plain + native CRT/3p `.lib`s | 802,911 (9.233%) | 182,606 (2.550%) | 45 | +1,650 | -608 | -4,432 | 6 | 5 (`0x4010C0`) | **19,456** | **5,986** | 1,461 | 34.3% | **34.6%** |
| `exp6`: loose, grouped by subsystem | 769,659 (8.850%) | 164,382 (2.296%) | 45 | +386 | -1,008 | -3,912 | 4 | 4 (`0x401040`) | 11,364 | 5,362 | 1,468 | 34.7% | 31.1% |
| `exp8`: 5 third-party `.lib`s + loose engine | 779,504 (8.963%) | 172,947 (2.415%) | 45 | +1,744 | -592 | -3,976 | 4 | 4 (`0x401040`) | 15,231 | 5,539 | 1,456 | — | — |
| `exp1`: 36 subsys `.lib`s (GOG) + libobjs | 763,199 (8.776%) | 166,906 (2.331%) | **46** | +272 | -992 | -4,040 | 4 | 4 (`0x401040`) | 7,620 | 4,752 | 1,447 | 32.8% | 31.3% |
| `exp2`: 36 subsys `.lib`s (GOG), native CRT | 779,158 (8.959%) | 169,524 (2.367%) | **46** | +336 | -1,120 | -4,496 | 4 | 4 (`0x401040`) | 7,594 | 4,755 | 1,462 | **36.1%** | 31.2% |
| `exp7`: 36 subsys `.lib`s before libobjs | 767,585 (8.826%) | 170,628 (2.383%) | **46** | **+256** | -928 | -4,040 | 5 | 5 (`0x4010C0`) | 7,600 | 4,658 | 1,447 | 34.8% | 32.4% |
| `exp9`: 12 BioWare macro `.lib`s + libobjs | 756,707 (8.701%) | 162,538 (2.270%) | 45 | +2,256 | -512 | -4,040 | 4 | 4 (`0x401040`) | 8,186 | 4,636 | 1,441 | — | — |
| `exp10`: 12 BioWare macro `.lib`s, native CRT | 780,101 (8.970%) | 168,363 (2.351%) | 45 | +2,336 | -736 | -4,528 | 4 | 4 (`0x401040`) | 8,203 | 4,850 | 1,454 | — | — |
| `exp3`: 36 subsys `.lib`s (alpha), native CRT | 710,133 (8.166%) | 145,428 (2.031%) | 38 | -29,792 | -1,440 | -4,528 | 5 | 5 (`0x4010C0`) | 5,686 | 4,405 | 1,488 | 31.8% | 32.3% |
| `exp4`: 1 giant `Engine.lib`, native CRT | 710,747 (8.173%) | 144,612 (2.019%) | 38 | -29,918 | -1,376 | -4,464 | 4 | 4 (`0x401040`) | 5,744 | 4,426 | 1,485 | 35.8% | 34.3% |

### Key Q1 Findings
- **(a) `.obj` link order:** Static `.lib` demand-loading pulls members in symbol-resolution DFS/BFS order from `WinMain`/`EclipseGame_Main`, causing `in_order` to drop from `19,440` (loose `smart_non_stray_16k`) to `7,600–8,203` (GOG-ordered `.lib`s) and `5,686–5,744` (alphabetical / giant `.lib`). Demand-loading cleanly omits **35–38 synthetic COMDAT-only split `.obj`s** (`~6,054 B` `.text`, including `MemberFunctionMessageHandler.cpp.obj`, `ContainerLinkDefsD.cpp.obj`, `ECDynArray_Online.cpp.obj`, etc.) whose symbols are already defined by real TUs (`ann_linked` stays `24,631/24,631`).
- **(b) `/OPT:ICF` keeper selection:** Static `.lib`s have **zero stabilizing effect** on ICF keepers. On `DAThreadManager.cpp.obj` (`.obj` #1), `exp1`/`exp2`/`exp4`/`exp8`/`exp9`/`exp10` flip `??$_Allocate@D@std@@` into `DAThreadManager` at `0x004010A0` (shifting `Create@ThreadManager` from `0x004010C0` to `0x00401120`, `+96 B`); `exp7` keeps `Create` at `0x004010C0` and wins `~basic_string` at `0x004012F0` while losing `erase@basic_string` (`-144 B` by `Back`). Globally, `keeper == earliest_obj` remains `~34%` across every strategy.
- **(c) Exact-VA prefix:** `baseline` hits `6` annotated functions (`0x00401000..0x00401740`, diverging at `0x00401150` on all functions and `0x004017D0` on annotated functions); static `.lib` builds hit `4–5` (`0x00401040` or `0x004010C0`).
- **(d) Non-zero `exe_accuracy` & 4 KB pages:** Loose `smart_non_stray_16k` remains highest (`206,402 B` nz, `2.882%`). In `exp1`/`exp2`/`exp7`, `.CRT$XCU` shifts by `+24 B`, snapping `.rdata` page `#5` (`0x005000..0x006000`, `EclipseGame_Main.cpp.obj` string/float block, previously at constant `-24 B` shift) to a **100% identical 4 KB page (`1,875` non-zero B)** — raising total matched 4 KB pages from `45` (all `.data` BSS zeros) to **`46`**.
- **Why `exp3`/`exp4` shrank `.text` by `-30 KB`:** Different `.lib` pull order changed which debug-info bucket (Bucket A non-`/Z7` vs Bucket B `/Z7`) won hundreds of pick-any COMDATs, allowing `+299` to `+346` extra ICF folds (`icf_groups`: `3,054 -> 3,353–3,400`).

---

## Q2: Exact VC8 `link.exe` `/OPT:ICF` Mechanism & Flag Experiments

### 2.1 Disassembly of `C:\toolchains\msvc8\VC\bin\link.exe`
- **Entry point:** `0x00455830` (called from `0x0046AF15`).
- **Pre-hashing (`0x00453FD0`):** hashes every candidate `CON` (`0x004539F0`), then runs **3** call-graph hash propagation passes (`0x00454020: mov ebp, 3`, calling `0x00453C90`).
- **Iteration count (`[0x4a5304]`):** initialized to **`1`** in `.data`. `/OPT:ICF` without an integer leaves `[0x4a5304] = 1` (`0x0046EB98: jge 0x46ebe3`); `/OPT:ICF=N` or `/OPT:ICF,N` writes `N` (`0x0046EBDE` / `0x0046ED71`).
- **Unstable `qsort` (`0x004558E2`):** calls `MSVCR80.dll!qsort(bucket->rgpcon, bucket->cpcon, 4, 0x004538A0)`.
- **Tie-free comparator (`0x004538A0..0x004539E7`):** compares only:
  1. `pcon->flags & 0x2000` (only when `g_pimage[0x162] != 0`),
  2. `byte [aux_hdr + 0x11]`,
  3. `pcon->cReloc` (`[pcon+0x20]`, masked to 0 if `pmod[0xac]` bit 11 set),
  4. `cbRawData` (`[pcon+8] - [pcon+0x1c]`),
  5. `[aux_hdr + 8]`,
  6. `pcon->checksum` (`[pcon+0x28]`).
  If all 6 fields match, `0x004539E4` executes `xor eax, eax; ret` (**zero tie-breaker**).
- **Keeper selection (`0x00455730`):** iterates `i` from `run_start` to `run_end - 1`; for each unfolded `rgpcon[i]`, scans `j = i+1..run_end` and folds every `FIdenticalCon` (`0x00455310`) match into `rgpcon[i]` via `FoldCon` (`0x004541C0`). Because `MSVCR80!qsort` partitions the entire `~40,000`-COMDAT `.text` array with median-of-3 pivots and swaps equal elements arbitrarily, whichever `CON*` lands at `run_start` wins.
- **Debug-info bucket barrier (`0x00455344` in `FIdenticalCon`):** `cmp [pcon1+4], [pcon2+4]; jne return_false`. Under `/DEBUG`, COMDATs from `/Z7` `.obj`s (`413` Bucket B `.obj`s with `.debug$T` + associative `.debug$S`) and non-`/Z7` `.obj`s (`803` Bucket A `.obj`s with `.debug$F` FPO only) have different `pcon->flags` and **never fold with each other regardless of `/OPT:ICF=N`**.

### 2.2 Linker Flag & Perturbation Measurements

| Experiment | Total Raw | Total Non-Zero | Pages | `.text` Delta | `.rdata` Delta | Ann Exact / Prefix | `main_vas` / `icf_groups` | Notes |
|---|---:|---:|---:|---:|---:|---|---:|---|
| Baseline (`/OPT:ICF /DEBUG`, 94-ch PDB) | 842,857 (9.692%) | 206,402 (2.882%) | 45 | +1,664 | -592 | 17 / 6 (`0x401740`) | 33,671 / 3,054 | GOG PE flags exact match |
| `/OPT:ICF=1 /DEBUG` (107-ch PDB) | 840,703 (9.667%) | 206,122 (2.878%) | 45 | +1,664 | -576 | 17 / 6 (`0x401740`) | 33,671 / 3,054 | `.text` 0 B diff; `.rdata` +16 B from PDB path |
| `/OPT:ICF=2 /DEBUG` | 840,703 (9.667%) | 206,122 (2.878%) | 45 | +1,664 | -576 | 17 / 6 (`0x401740`) | 33,671 / 3,054 | **0 B diff vs `/OPT:ICF=1` in `.text`/`.data`** |
| `/OPT:ICF=5 /DEBUG` | 840,703 (9.667%) | 206,122 (2.878%) | 45 | +1,664 | -576 | 17 / 6 (`0x401740`) | 33,671 / 3,054 | **0 B diff vs `/OPT:ICF=1` in `.text`/`.data`** |
| `/OPT:ICF=10` & `/OPT:ICF,10` (`/DEBUG`) | 840,703 (9.667%) | 206,122 (2.878%) | 45 | +1,664 | -576 | 17 / 6 (`0x401740`) | 33,671 / 3,054 | **0 B diff** (`ICF savings = 1,547,390 B`) |
| `/OPT:NOICF /DEBUG` | 200,869 (2.310%) | 112,288 (1.568%) | 0 | +1,483,504 | +268,192 | 4 / 4 (`0x401040`) | 43,311 / 1,948 | `cross_obj_icf = 0` |
| `/OPT:ICF` **without `/DEBUG`** | 629,175 (7.235%) | 141,497 (1.976%) | 23 | **-86,688** | -5,840 | 7 / 5 (`0x4010C0`) | 38,474 / 3,779 | Folds `_Xlen` (`0x5D9900`) & `-88 KB` cross-bucket |
| Perturb: swap `#1200 <-> #1201` (CRT) | 833,823 (9.588%) | 201,121 (2.809%) | 45 | +1,664 | -560 | 16 / 6 (`0x401740`) | 33,671 / 3,054 | **Flips `58 / 1,433 (4.0%)` ICF keepers!** |
| Perturb: swap `#1500 <-> #1501` (libjpeg) | 844,885 (9.715%) | 207,619 (2.899%) | 45 | +1,664 | -560 | 17 / 6 (`0x401740`) | 33,671 / 3,054 | **Flips `0 / 1,435 (0.0%)` ICF keepers** (no COMDATs) |

- **GOG linker flag parity:** GOG PE headers (`Linker 8.0`, `Characteristics 0x0122`, `DllCharacteristics 0x0000`, `Subsystem 4.00`, `Stack 1048576/4096`, `Heap 1048576/4096`, `Debug RSDS 120 B` with 95-char `DragonAge.pdb`) match our existing `no_order_audit.py` flags exactly. No linker flag is wrong; the only CodeView sensitivity is keeping the `/PDB:` path `<= 95` characters (`120 B` record vs `136 B` for longer worktree paths).

---

## Q3: Why `.rdata` Matches Only `43,032 B` (6.85%) Non-Zero & `.data` Only `5,122 B` (3.44%) Non-Zero

### 3.1 Structural Breakdown (Relocated VA Pointers vs Non-Relocated Data)

| Section | Total Bytes | Relocated Non-Zero Matched | Non-Relocated Non-Zero Matched | Global Shift Scan (`.rdata` non-zero) |
|---|---:|---:|---:|---|
| **`.rdata`** | `1,134,880` | `16,702 / 253,511` (`6.59%`) | `26,330 / 374,914` (`7.02%`) | `0`: `43,032` (`6.85%`); `+352`: `40,648` (`6.47%`); `+480`: `42,928` (`6.83%`); `+496`: `41,732` (`6.64%`) |
| **`.data`** | `383,720` | `191 / 13,231` (`1.44%`) | `4,931 / 135,647` (`3.64%`) | Section VA shifted `-0x1000` (`0xBEF000` vs `0xBF0000`); init-`.data` rel shift `0`: `5,568` (`3.74%`), `-480`: `6,417` (`4.31%`) |

Per-subsection non-zero match at shift `0` in `.rdata`:
- `.idata$5` (`2,064 B`): `488 / 1,443` (`33.8%`)
- `.CRT$XCU` (`12,032 B`): `224 / 1,999` (`11.2%`)
- `.rdata` main (`510,008 B`): reloc `3,103 / 107,135` (`2.9%`), non-reloc `11,766 / 247,469` (`4.8%`)
- `.rdata$r` (`215,636 B`): reloc `5,997 / 65,101` (`9.2%`), non-reloc `864 / 19,883` (`4.3%`)
- `.rdata$sxdata` (`17,448 B`): `3,624 / 12,752` (`28.4%`)
- `.xdata$x` (`352,540 B`): reloc `7,375 / 79,021` (`9.3%`), non-reloc `8,554 / 71,359` (`12.0%`)
- `.idata$4` (`2,064 B`): `337 / 1,256` (`26.8%`); `.idata$6` (`15,128 B`): `504 / 14,000` (`3.6%`); `.edata` (`6,624 B`): `193 / 5,919` (`3.3%`, shifts by exact `+592 B` = total `.rdata` deficit)

**Why a single `+352 B` shift does NOT rescue `.rdata`:** `.rdata(main)` has `828` distinct constant-shift runs whose shifts swing from `-444 KB` to `+255 KB` — and **40.3%** of non-zero `.rdata` bytes are 32-bit VA pointers that break whenever `.text` or `.rdata` shifts by even 16 bytes.

### 3.2 Top 10 Concrete `.obj` / Ordering Causes Shifting `.rdata` & `.data` After the First 25 Symbols

1. **`MemberFunctionMessageHandler.cpp.obj` (`43,624 B` = `23.7%` of all initialized `.data`, internal spread `179,704 B`):** A single synthetic TU placed at `.obj` #115 (`Online`, `.data` offset `0x00344C`) absorbs hundreds of `??_R0` RTTI TypeDescriptors & vftables from across `Messaging`/`Game`/`GUI`, instantly creating a **`-41 KB` to `-43 KB` shift cliff** for every downstream `.obj` in `.data(init)` (`ContentManager` `-43,520 B`, `MaterialStateOverride` `-41,280 B`, `ScaleformManager` `-41,348 B`, `ECDynArrayInstantiations` `-41,360 B`, `DragonAgeGUISystem` `-38,688 B`, `CClientOptions` `-38,528 B`, `CCParty` `-26,320 B`, `CCCreature` `-23,076 B`, `Journal` `-20,820 B`).
2. **`.CRT$XCU` deficit (`12,032 B` vs GOG `12,412 B`, `-380 B` + alignment -> `+336 B` initial `.rdata` shift) & `.data` `-0x1000` page shift:** Starts `.rdata(main)` (`DAThreadManager.cpp.obj` `0x0037C8`) `+336 B` off from byte 0 AND leaves `.rdata` `-592 B` short of the `0x115000` page boundary, shifting the entire `.data` section `-4,096 B` early (`0x00BEF000` vs `0x00BF0000`).
3. **`EclipseGame_Main.cpp.obj` (`.obj` #2: `9,764 B` `.rdata`, spread `6,324 B`; `3,660 B` `.data`, spread `40,180 B`):** Immediately after `DAThreadManager`'s exact `0`-shift `.data` prefix (`0x000004..0x0000BC`) and `+336 B` `.rdata` prefix, `EclipseGame_Main`'s intra-TU string/vftable emission order and `/GF` COMDAT ownership bounce `.rdata` shifts across `+2,428 -> +832 -> +364 -> +2,172 -> -424 -> -3,896 -> -24 -> -4,460 B` and `.data` RTTI (`Attribute<T>`, `wstringstream`) by up to `+39,152 B`.
4. **26 data-only `none_objs` dumped at the end of `link.rsp` (`2,140 B` `.rdata`, `128 B` `.data`):** `keys.cpp.obj` (`592 B`, **`-444,192 B`**), `WorldConstants.cpp.obj` (`524 B`), `NetLayerConstants.cpp.obj` (`252 B`), `ExeConstants.cpp.obj` (`228 B`, `-18,320 B`), `FaceFXConstants.cpp.obj` (`204 B`), `TakeScreenshotMessage.cpp.obj` (`128 B` `.data`), plus 20 other `*Constants.cpp.obj` files have no `// FUNCTION:` annotations, so `build_object_order` appends them after all code `.obj`s.
5. **Unextracted / late-placed library members (`-431 KB` to `-75 KB`):** `tinyxml:tinyxmlerror.obj` (`284 B`, `-430,616 B`), `nxustream2:NXU_tinyxmlerror.obj` (`396 B`, `-430,128 B`), `dxguid:dxguid.obj` (`360 B`, `-124,248 B`), `LIBCMT:atan_table.obj` (`6,160 B`, `-75,184 B` — `1,450` hits at `0 B` internal spread!), `093-m.obj` (`1,800 B`, `+49,468 B`), and `000-zutil.obj.obj` (`1,456 B`, `+10,528 B`, spread `191,624 B`).
6. **High-spread monolithic `.rdata` engine/3p TUs (`FeslCore`, `OnlineFeatures`, `XMLToGff4Converter`, `ScriptCommand`):** `FeslCore.cpp.obj` (`15,712 B`, median `-784 B`, spread `15,556 B`), `OnlineFeatures.cpp.obj` (`12,160 B`, median `-576 B`, spread `10,220 B`), `XMLToGff4Converter.cpp.obj` (`9,308 B`, median `-1,856 B`, spread `17,468 B`), and `ScriptCommand.cpp.obj` (`27,228 B`, median `-240 B`, spread `2,276 B`) have large intra-TU string/vftable ordering drift.
7. **`ObjectNode.cpp.obj` & `ObjectNodeEmitterSprite.cpp.obj` (`+255 KB` / `+251 KB` `.rdata` COMDAT spikes):** Pooled strings/vftables owned here in our build belong `+251–255 KB` later in GOG's `.rdata(main)`.
8. **Misplaced mid-binary `.obj`s in `.rdata` (`±62 KB`):** `PhysicsControllerBox.cpp.obj` (`+62,080 B`), `SharedCharacterStage.cpp.obj` (`-62,072 B`), and late engine/Scaleform drift (`+9,848 B` to `+10,784 B` across `GFxTagLoaders`, `CNetLayerInternalWin32`, `CGameObject`, `AnimBase`, `MovementAnimController`).
9. **Misplaced RTTI-heavy `.obj`s in `.data(init)` (`±107–133 KB`):** `GFxJpegSupportCtor.cpp.obj` (`±132,852 B`), `CLCDBase.cpp.obj` / `MaterialStateOverride.cpp.obj` (`±128,700 B`), and `GUIStore.cpp.obj` (`±107,916 B`) create sharp `.data(init)` discontinuities.
10. **Lockstep large `.rdata` tables shifted by upstream cumulative drift (`+400 B` to `+1,816 B`):** `583-m.obj` (`23,120 B`, exact `+400 B`, spread `0`), `912-m.obj` (`14,352 B`, exact `+400 B`, spread `0`), `005-NXU_schema.obj.obj` (`16,296 B`, `+1,816 B`, spread `4`), `Input.cpp.obj` (`9,296 B`, `-88 B`, spread `0`), `InputWord.cpp.obj` (`8,736 B`, `+1,656 B`, spread `0`), `MessageFactories.cpp.obj` (`8,240 B`, `+1,448 B`, spread `0`), `008-compress.obj.obj` (`8,200 B`, `+1,440 B`, spread `0`), `019-m.obj` (`7,952 B`, `+1,800 B`, spread `8`) — over `100 KB` of byte-accurate tables ready to snap into place once upstream `.CRT$XCU` and misplaced `.obj` deltas close.

---

## Q4: Tooling Improvements Verified

- **`tools/link/exe_accuracy.py`:** Added non-zero identical byte counts (`non_zero`, `non_zero_gog`, `non_zero_pct`) and matched 4 KB page counts (`pages`, `total_pages`) per section and in `TOTAL` (backward-compatible additive JSON keys).
- **`tools/link/no_order_audit.py`:** Added opt-in zero-hack `static_libs` strategy (archives non-Main subsystems via VC8 `lib.exe`), fixed `analyze_leading_comdats` to strip `lib:` prefixes for archive members, and surfaced non-zero accuracy and matched 4 KB pages in JSON and console tables.
