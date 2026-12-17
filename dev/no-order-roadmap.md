# Stage 2 No-`/ORDER` Address-Parity Audit & 10K/25K-Address Roadmap

**Audit baseline:** Real VC8 SP1 `link.exe` **zero-`/ORDER`** links run by `tools/link/no_order_audit.py` against the Wave 18 plain object snapshot (`a8b17fc2b5`: `1,609` compiled plain `.obj` files, `427` pre-extracted library member `.obj` files, `25,211` annotated functions, `24,697` `/INCLUDE` roots, `37` libraries, `/DEBUG /OPT:REF /OPT:ICF`, `0` annotated byte diffs, PE `.text` VirtualSize `7,180,026 B` vs GOG `7,177,898 B` = **`+2,128 B` / `0` raw pages delta**).

**Goal:** Eliminate dependence on `/ORDER` so VC8 `link.exe` naturally lays out `.text` at GOG `DAOrigins.exe` (`1.05.13263.0`) virtual addresses (`delta == 0`) from `.obj` link order and native compilation alone — marching No-`/ORDER` exact VAs from **`35` -> `1,000` -> `10,000` -> `25,000+`**.

---

## 1. Executive Summary & Strategy Comparison (Zero `/ORDER`)

Running `tools/link/no_order_audit.py` across all 5 `.obj` link-order strategies (no `/ORDER` flag passed to `link.exe`):

| Strategy | Link (s) | Ann Linked | **Exact VAs (`delta == 0`)** | Global LIS (`InOrder`) | Lockstep Runs | Ann `Runs>=16` | Comb Exact (`+lib`) | Comb `Runs>=16` | Prefix Ann | **Prefix All Fns** | **Prefix Bytes** |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| `lowest_va` | 11.3 | 25,204 | 5 | 13,587 | 11,941 | 3,275 | 5 | 4,676 | 5 | 9 | 336 B |
| `median_va` | 10.8 | 25,205 | 8 | **17,058** | 11,840 | **3,510** | 8 | **4,858** | 5 | 9 | 336 B |
| `primary_cluster_start` | 10.6 | 25,204 | 16 | 16,170 | 11,885 | 3,335 | 16 | 4,702 | 5 | 9 | 336 B |
| `layout_smart` | 11.2 | 25,204 | 17 | 16,260 | 11,854 | 3,392 | 21 | 4,745 | 5 | 9 | 336 B |
| **`smart_non_stray` (primary)** | 15.4 | 25,205 | **35** | 16,711 | **11,824** | 3,415 | **35** | 4,741 | **5** | **9** | **336 B** |

### Key Headline Metrics (`smart_non_stray`, Zero `/ORDER`)

- **Exact GOG-matching VAs (`delta == 0`):** **`35 / 25,205`** annotated functions (`35 / 26,924` combined with `1,719` placed library COMDATs):
  - **`5`** true contiguous prefix annotated functions (`src/Core/DAThreadManager.cpp`, `0x00401000..0x004010C0`).
  - **`30`** accidental zero-crossings where the drifting shift curve crosses `0 B` (`src/Online/DADM.cpp`: 19 at `0x004A4DC0..0x004A56C0`, `src/Scripting/ScriptCommand.cpp`: 6 at `0x0065FB90..0x00660200`, `src/App/EngineServices.cpp`: 2 at `0x004C01A0..0x004C0260`, `src/Rendering/SelectionBox.cpp`: 1 at `0x00554E10`, `src/Game/CCCreature.cpp`: 1 at `0x006A8EE0`, `src/Input/RawInputWin32.cpp`: 1 at `0x008804F0`).
- **Longest contiguous exact-VA prefix from `0x00401000`:**
  - **All main-`.text` functions (annotated + unannotated COMDATs):** **`9` functions** (`0x00401000..0x00401130`, **`336 B`**), identical across all 5 strategies.
  - **Annotated functions only:** **`5` functions** (`0x00401000..0x004010C0`).
- **Latent lockstep capacity already present without `/ORDER`:**
  - **`17,058 / 25,205` (`67.7%`)** annotated functions are already in globally monotonic GOG order (`median_va`; `16,711` / `66.3%` under `smart_non_stray`).
  - **`4,741`** combined functions (`3,415` annotated + `1,326` library COMDATs) are **already in lockstep runs of `>= 16`** (`4,858` under `median_va`), and **`13,036`** combined (`11,682` annotated) are **already in lockstep runs of `>= 4`**. These runs require **zero internal changes** — they snap to `delta == 0` the instant their upstream shift reaches `0 B`.

---

## 2. Prefix Forensics: Exact Anatomy of the First Divergence at `0x00401150`

Every strategy hits the exact same 9-function / 336-byte prefix inside `src/Core/DAThreadManager.cpp`:

| # | GOG VA | GOG Function | Our VA (`smart_non_stray`) | Our `.obj` & Symbol | Status |
|---:|---|---|---|---|---|
| 0 | `0x00401000` | `Eclipse::DAThreadManager::DAThreadManager` | `0x00401000` | `DAThreadManager.cpp.obj` `??0DAThreadManager@Eclipse@@QAE@XZ` | **EXACT** |
| 1 | `0x00401020` | `Eclipse::DAThreadManager::IsMultithreaded` | `0x00401020` | `DAThreadManager.cpp.obj` `?IsMultithreaded@DAThreadManager@Eclipse@@UAE_NXZ` | **EXACT** |
| 2 | `0x00401030` | `Eclipse::DAThreadManager::~DAThreadManager` | `0x00401030` | `DAThreadManager.cpp.obj` `??1DAThreadManager@Eclipse@@UAE@XZ` | **EXACT** |
| 3 | `0x00401040` | `std::bad_alloc::bad_alloc(const char*)` | `0x00401040` | `DAThreadManager.cpp.obj` `??0bad_alloc@std@@QAE@PBD@Z` | **EXACT** |
| 4 | `0x00401060` | `std::bad_alloc::~bad_alloc` | `0x00401060` | `DAThreadManager.cpp.obj` `??1bad_alloc@std@@UAE@XZ` | **EXACT** |
| 5 | `0x00401070` | `std::bad_alloc::scalar deleting destructor` | `0x00401070` | `DAThreadManager.cpp.obj` `??_Gbad_alloc@std@@UAEPAXI@Z` | **EXACT** |
| 6 | `0x004010A0` | `std::bad_alloc::bad_alloc(const bad_alloc&)` | `0x004010A0` | `DAThreadManager.cpp.obj` `??0bad_alloc@std@@QAE@ABV01@@Z` | **EXACT** |
| 7 | `0x004010C0` | `Multithreading::ThreadManager::Create` | `0x004010C0` | `DAThreadManager.cpp.obj` `?Create@ThreadManager@Multithreading@@SAPAV12@XZ` | **EXACT** |
| 8 | `0x00401130` | `Eclipse::DAThreadManager::scalar deleting dtor` | `0x00401130` | `DAThreadManager.cpp.obj` `??_EDAThreadManager@Eclipse@@UAEPAXI@Z` | **EXACT** |
| 9 | `0x00401150` | `std::copy<Elem12*,Elem12*>` (followed by `std::string` COMDATs through `0x0040173F`) | `0x00401150` | `DAThreadManager.cpp.obj` `ECDynArray<Thread*>::Back` (**GOG `0x00401740`**) | **FIRST DIV (`-1,520 B`)** |

**Why it breaks:** In GOG, `DAThreadManager.cpp.obj` is the very first `.obj` on the link line and instantiates `1,520 B` of STL COMDATs (`std::copy<Elem12*>`, `std::_Uninit_fill_n`, `std::string::_Tidy`, `erase`, `_Copy`, `__catch$`, `~string`, `_Grow`) between `0x00401150` and `0x0040173F` before `ECDynArray<Thread*>::Back` (`0x00401740`). Our `DAThreadManager.cpp` does not instantiate those STL COMDATs, so `Back` slides forward to `0x00401150` (`-1,520 B`), immediately knocking the rest of `Main/Core/App` off exact VAs. Subsequent early shifts in `0x00401740..0x00413170` compound through `DAThreadManager` (`-512 B` at `0x00401BD0`), `TaskRunInline` -> `Attribute.cpp` (`-176 B`), `IGUISystem.cpp` (`+1,248 B` at `0x00401ED0`), `EclipseGame_Main.cpp` (`-3,056 B` / `+3,664 B` / `-2,624 B`), and finally `src/Data/AttributeIntText.cpp` (`+35,168 B` jump at `0x00413170` from 35 missing-`hdrstop` leading COMDATs!).

---

## 3. Regional Breakdown & Latent Lockstep Unlock (`smart_non_stray`)

| Region (`VA Range`) | GOG Fns | Ann Linked | Exact | InOrder | Runs | Ann `R>=16` | Lib Linked | Comb `R>=16` | Modal Unlock | Net Shift Delta |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| **Main/Core/App** (`0x00401000..0x00416D60`) | 452 | 190 | 5 | 127 | 97 | 43 | 0 | 43 | 26 | `-4,960 B` |
| **Early Scaleform + Fesl + DirtySDK** (`0x00416D60..0x00451780`) | 1,749 | 1,677 | 0 | 1,004 | 712 | **471** | 0 | **471** | 136 | **`-176 B`** |
| **Renderer/Online/Resources/GUI-Engine** (`0x00451780..0x005B5E70`) | 7,508 | 5,357 | 22 | 3,820 | 2,542 | 594 | 96 | 594 | 53 | `+6,448 B` |
| **Game/World/GUI/Scripting** (`0x005B5E70..0x0080E280`) | 12,035 | 9,717 | 7 | 5,916 | 4,974 | **1,178** | 0 | **1,178** | 82 | `+9,264 B` |
| **Anim/Physics/D3D/Input + zlib/expat** (`0x0080E280..0x00897440`) | 2,513 | 1,553 | 1 | 1,116 | 703 | 109 | 45 | 147 | 51 | `-10,112 B` |
| **LogitechLCD + NxuStream2 + libcpmt + libcmt** (`0x00897440..0x00909000`) | 2,207 | 104 | 0 | 73 | 57 | 0 | **1,498** | **1,235** | **364** | **`-928 B`** |
| **Scaleform + libjpeg** (`0x00909000..0x00A1D000`) | 5,405 | 4,698 | 0 | 3,018 | 2,149 | 540 | 77 | 593 | 71 | `-5,341 B` |
| **Late engine / Pathfinding / NVAPI** (`0x00A1D000..0x00A6E9A0`) | 1,757 | 1,534 | 0 | 1,296 | 463 | 449 | 3 | 449 | 92 | `+2,011 B` |
| **`.text$x` / `.text$yc` / `.text$yd`** (`0x00A6E9A0..0x00B00000`) | 25,991 | 375 | 0 | 341 | 131 | 0 | 0 | 0 | 26 | `-352 B` |

**Standout lockstep islands ready to snap to `delta == 0`:**
1. **`lib:libcmt` / `lib:nxustream2` / `lib:libcpmt` (`0x008A29F0..0x00908FFF`):** **`1,235`** functions in `runs >= 16` (`234` at `-592 B` in `libcmt/313-m.obj`, `185` at `-320 B` in `nxustream2/011-m.obj`, `127` at `-592 B` in `libcmt/588-m.obj`, `91` at `-336 B`, `68` at `+464 B`, `53` at `-304 B`, `53` at `-288 B`, `51` at `-519 B`) — already within `~300–592 B` of exact GOG addresses!
2. **`Early Scaleform + Fesl + DirtySDK` (`0x00416D60..0x00451780`):** Net internal drift across all `1,749` functions is only **`-176 B`**, with **`471`** functions already in `runs >= 16` (`ProtoUpnp.cpp`: 96 at `-5,168 B`, `TagField.cpp`: 80 at `-5,152 B`). Zeroing the `-4,960 B` drift in `Main/Core/App` immediately unlocks this entire band!
3. **`Late engine / Pathfinding / NVAPI` (`0x00A1D000..0x00A6E9A0`):** `1,296 / 1,534` (`84.5%`) in-order, `449` in `runs >= 16` (`CNetLayerSessionInfo.cpp`: 73 at `-3,552 B`), only `+2,011 B` net drift.

### 3.1 What decides the library island's offsets (NXU, libcpmt, libcmt: `0x0089B990..0x00908DE8`)

Measured on the `claude/w21-noorder-libs` build (`smart_non_stray`, zero `/ORDER`); pairs are the placed members'
COMDATs found in the map (1,504 in the island).

- **The island's absolute offset is the upstream drift.** Its entry delta equals the exit delta of the LCD wrapper
  objects just before it (`CLCDGfx.cpp` `0x0089B800`: `+1,216` -> NXU entry `+1,184`; after the changes below `+2,848`
  -> `+2,800`), and it moves between links whose library members are identical, because ICF (below) reshuffles the
  engine code upstream. No island exact VA is possible until that drift is `0 B`; exact island VAs stayed `0`.
- **Member order (fixed).** In a link with explicit members, the island's order is the members' keys. `libmembers.place`
  keyed a member by the lowest address any of its code matched, including COMDATs other members also define:
  `_ctype.obj` took `0x008E18C1`, the `_LocaleUpdate::_LocaleUpdate` inline that 52 libcmt members define (its own code
  is at `0x008E55FE`), and moved 988 B of `is*` functions 15 KB early (the roadmap's `+464 B` run and the `-16,066 B`
  hole); NXU's `tinyxmlparser`/`tinystr` were keyed by shared TinyXML inlines inside `NXU_tinyxml` (`+7,168 B` swing),
  and the global TinyXML library likewise (`+7,280 / -8,704 B` swings at `0x004B5000`). Now a member is keyed by the
  lowest address only it claims (93 members re-keyed, 7 moved in order). Internal swings (sum of `|step|` between runs
  of 8+): **50,690 B -> 724 B**.
- **Missing member (fixed).** `llshr.obj` (`__allshr`, one plain 16-aligned `.text`, 33 B) sits at `0x008E5A60` where
  the address table has no function, so it was never placed and was pulled at the end of `.text` (`-45 B` step after
  `__allmul`). Single-section assembler members now get the same raw scan as unnamed COMDATs; it is the only member
  this adds; the 14 assembler members it re-keys to their section start keep their order.
- **ICF keeper choice (not fixable in the island).** Every remaining step of 16 B or more is a fold class whose kept body
  lies in another module than in the exe: NXU `getBaseType`/`Stub::Return*` 6-byte stubs kept in engine or GFx code,
  `NxArray` destructors, NXU-vs-global TinyXML (`ConvertUTF32ToUTF8`, `StringEqual`, `SkipWhiteSpace`: the `-272..-544 B`
  step at `0x008DE120`), CRT `output*.obj` static `write_char/write_multi_char/write_string` copies (`-80..-160 B` then
  back), the 3-byte `xor eax,eax; ret` CRT stubs. Proof that the keeper is a whole-link property
  (scratch probe `scratch/w21libs/icf/icf*.py`, not committed; real link.exe, no `/ORDER`): with N identical external functions in N objects the
  body lands in the object at link position 2/2, 1/3, 2/4, 5/5, 6/6, 6 or 7/7 (forward vs reversed), 5/8, 7/10; the
  order main calls them and their names change nothing; adding 1..40 unrelated, non-identical functions in one more
  object (before or after) moves the keeper of a 6-copy class among u3/u4/u5/u6. Reducing the 24,699 `/INCLUDE` roots
  to the 250 needed leaves every island delta unchanged, so roots do not matter. The keepers can only match the exe once the
  link's whole COMDAT set and order do.
- **Left over, not ICF (21 B):** two 5-byte libcpmt forwarders (`0x008E07B7`, `0x008E0A7C`) that only unannotated STL
  instances call in the exe (`basic_ostream<wchar_t>` inserters, `num_get<wchar_t>`), dropped by `/OPT:REF` in ours
  (absorbed by `memset`'s 16-byte alignment at delta 0); 7 B of int3 before `_snwprintf` (`0x008E7720`): the empty
  16-aligned `.text` of `huge.obj` or `atlssup.obj` (the only two such members, neither placeable by code; which one
  needs the `.data` order, `huge.obj` has 8 B of `.data`) pulled between `vswprint.obj` and `snwprint.obj`; 4 B at
  `0x008E300B` inside `wincrt0.obj`'s span with no body in our image. The odd offsets (`-509/-514/-519 B`) are these
  bytes before the next 16-aligned assembler section rounds the delta again.
- **Library versions:** placed KB971090 members match the exe's bytes (relocations masked); the `output.obj` differences
  noted in `BUILD.md` are the ICF keepers above, not code.
- **Natural pulls (no explicit members), for a plain link:** with `NxuStream2`, `libcpmt`, `libcmt` searched first, in
  that order, link.exe reproduces the exe's block order and libcpmt's member order exactly (19/19 in order), NXU 13/18
  and libcmt 194/318: members are pulled in the order their symbols are first referenced (the exe's libcmt starts
  `typinfo`, `memcpy_s`, `memmove_s`, `stdexcpt`, `invarg`, `throw`, `trnsctrl`, `secchk`: `DAThreadManager.obj`'s
  references). The rest follows our engine objects' reference order, so it is upstream.

| island (`0x0089B990..0x00908DE8`) | base (HEAD tools) | member keys | + `llshr.obj` (committed) |
|---|---:|---:|---:|
| internal steps (between runs of 8+), sum of `\|step\|` | 26, 50,690 B | 21, 724 B | 27, 1,615 B (21 B not ICF) |
| largest step | 16,530 B | 112 B | 544 B (ICF) |
| combined in runs >= 16 (audit region row) | 1,254 | 1,327 | 1,284 |
| at the modal delta (audit `ModUnl`) | 273 | 478 | 301 |
| exact VAs, island / global annotated | 0 / 14 | 0 / 5 | 0 / 10 |

Global (`smart_non_stray`): annotated in order 17,031 -> 17,026, annotated in runs >= 16 3,746 -> 3,854, combined in
runs >= 16 5,126 -> 5,301; the exact counts are accidental zero crossings that ICF reshuffles move. The `/ORDER` pure
link is unchanged (25,045 in order, 24,447 in runs >= 16, island steps identical: `/ORDER` places those COMDATs).
`no_order_audit.py` now re-places members when `placement.json` is older than `libmembers.py` or a member library.

---

## 4. Exact TU Classification Breakdown (`1,609` Compiled Plain TUs)

Every compiled plain `.cpp` TU in `manifest.json` (`1,609` total) partitions cleanly into 6 mutually exclusive categories (cross-checked against `tu_map.py`'s `1,730` proposed engine TUs):

| TU Category | Plain TUs | Share of TUs | Linked Main-`.text` Fns | Share of Main Fns | Key Characteristics |
|---|---:|---:|---:|---:|---|
| **1. Clean 1-to-1 TUs** | **988** | **61.4%** | **11,519** | **46.4%** | Single GOG cluster & exclusive `tu_map` owner (`489` already `in_order`, `333` have `#pragma hdrstop`) |
| **2. Merged multi-TU files** | **265** | **16.5%** | **6,548** | **26.4%** | Non-template `.cpp` spanning `>= 2` GOG TUs or `>= 2` significant clusters (`90` also have stray fns) |
| **3. Split-TU fragments** | **169** | **10.5%** | **2,556** | **10.3%** | Single contiguous cluster, but shares its `tu_map` GOG object with `>= 1` other `.cpp` file |
| **4. Stray-contaminated TUs** | **93** | **5.8%** | **2,380** | **9.6%** | Single primary TU dragged by 1–2 early/late stray annotations (`183` total files with strays incl. multi-TU) |
| **5. Centralized template files** | **63** | **3.9%** | **1,827** | **7.4%** | Explicit-instantiation / STL / template holding files spanning `0x10000..0x57A010` across `.text` |
| **6. Non-main-`.text` only** | **31** | **1.9%** | **0** | **0.0%** | `.text$x`/`.text$yc`/`.text$yd` or data-only support units |
| **Total** | **1,609** | **100.0%** | **24,830** | **100.0%** | **Exact 100% partition** (`+375` linked `.text$x/.yc/.yd` annotated fns = `25,205` total linked) |

### Root-Cause Totals Across All `1,578` Main-`.text` Plain `.obj` Files

- **Rank-misplaced `.obj`s (`our_rank != gog_rank`):** **`1,422 / 1,578`** (`90.1%`, cascaded by centralized template lumps, multi-TU spans, and stray annotations).
- **In-file out-of-order functions (`in_file_oob`):** **`5,801`** total:
  - **VC8 `c2.dll` bottom-up call-graph wave OOB (`coff_wave_oob`):** **`5,494`** across **`912` TUs** — highly concentrated: Top 10 TUs = `1,109` (`20.2%`), Top 25 = `1,836` (`33.4%`), Top 50 = `2,486` (`45.2%`), Top 100 = `3,284` (`59.8%`), Top 200 = `4,126` (`75.1%`).
  - **ICF / COMDAT won by another `.obj` (`icf_or_comdat_displaced`):** **`676`** functions.
  - **Actual source-file annotation order inversions (`src_oob`):** only **`140`** functions globally!
- **Missing `#pragma hdrstop`:** **`952 / 1,578`** plain TUs (`50` actively emit **`139` leading COMDATs = `32,128 B`** before their first annotated function; top 6 files alone emit `25,632 B` = `79.8%`!).

### Top 15 Centralized Template Holding Files (of `63`, `1,827` Fns)

| # | File | Fns | Tmpl Fns | Clusters | VA Span |
|---:|---|---:|---:|---:|---:|
| 1 | `src/Data/Attribute.cpp` | 454 | 453 | 24 | `0x4933B0` |
| 2 | `src/Messaging/OpenConsoleMessage.cpp` | 284 | 278 | 3 | `0x1F880` |
| 3 | `src/Core/ECDynArray.cpp` | 123 | 123 | 23 | `0x255F50` |
| 4 | `src/Messaging/MessageFactoryRegistry.cpp` | 111 | 111 | 14 | `0x3745E0` |
| 5 | `src/Core/ECDynArrayInstantiations.cpp` | 80 | 38 | 6 | `0x379FE0` |
| 6 | `src/ThirdParty_FaceFX/FxArray.cpp` | 53 | 48 | 1 | `0x11B80` |
| 7 | `src/Data/TemplateInstantiations.cpp` | 49 | 49 | 15 | `0x3C37C0` |
| 8 | `src/Data/PointerArrayMemberIteratorImpl.cpp` | 48 | 48 | 15 | `0x31B310` |
| 9 | `src/Core/ECDynArray_Graphics.cpp` | 46 | 46 | 8 | `0x947B0` |
| 10 | `src/Data/SmartDataConversions.cpp` | 45 | 45 | 14 | `0x28BF40` |
| 11 | `src/Physics/TemplateInstantiations.cpp` | 43 | 7 | 1 | `0x2760` |
| 12 | `src/ThirdParty_Scaleform/GASPrototype.cpp` | 42 | 42 | 5 | `0xAAED0` |
| 13 | `src/Rendering/Array.cpp` | 38 | 38 | 6 | `0x51C7A0` |
| 14 | `src/Rendering/ObjectNodeEmitterSprite.cpp` | 34 | 33 | 3 | `0x37C4E0` |
| 15 | `src/ThirdParty_Scaleform/GHashTemplateInstantiations.cpp` | 34 | 33 | 7 | `0x65720` |

*(Plus `src/ThirdParty_STL/STL_unit_01.cpp` [4 fns, 4 clusters, `0x356670`], `STL_unit_02.cpp` [2 fns, `0x15A090`], `src/Core/ContainerLinkDefsD.cpp` [`0x4A77D0`], `ContainerLinkDefsD_B.cpp` [`0x417D60`], `ECDynArrayCtors.cpp` [`0x57A010`], `Map.cpp` [`0x2E1920`], `StringMap_B.cpp` [`0x330800`].)*

### Top 15 Merged Multi-TU Files (of `265`, `6,548` Fns)

| # | File | Fns | Non-Primary Fns | Clusters | Keyed `tu_map` TUs | VA Span |
|---:|---|---:|---:|---:|---:|---:|
| 1 | `src/ThirdParty_Scaleform/GFxTextDocView.cpp` | 146 | 26 | 5 | — (3P) | `0x77ED0` |
| 2 | `src/ThirdParty_Scaleform/GASValue.cpp` | 58 | 16 | 3 | — (3P) | `0x652B0` |
| 3 | `src/ThirdParty_Scaleform/GFxASCharacter.cpp` | 74 | 12 | 3 | — (3P) | `0x5FFC0` |
| 4 | `src/ThirdParty_Scaleform/GFxTextLineBuffer.cpp` | 47 | 12 | 4 | — (3P) | `0x8F9B0` |
| 5 | `src/ThirdParty_Scaleform/GFxMovieRoot.cpp` | 172 | 10 | 5 | — (3P) | `0x57E90` |
| 6 | `src/ThirdParty_Scaleform/GFxTextFormat.cpp` | 29 | 10 | 4 | — (3P) | `0x7BDD0` |
| 7 | `src/ThirdParty_Scaleform/GASObject.cpp` | 58 | 9 | 5 | — (3P) | `0xA7420` |
| 8 | `src/ThirdParty_Scaleform/GFxCharacter.cpp` | 29 | 9 | 2 | — (3P) | `0x5C610` |
| 9 | `src/ThirdParty_Scaleform/GFxAction.cpp` | 162 | 7 | 5 | — (3P) | `0x3C4C20` |
| 10 | `src/ThirdParty_Scaleform/GASString.cpp` | 38 | 6 | 3 | — (3P) | `0x613D0` |
| 11 | `src/Core/Math.cpp` | 18 | 6 | 3 | 3 | `0x541800` |
| 12 | `src/ThirdParty_Scaleform/GFxStyledText.cpp` | 127 | 5 | 2 | — (3P) | `0x70D30` |
| 13 | `src/Animation/LookAt.cpp` | 29 | 5 | 2 | 2 | `0x12C510` |
| 14 | `src/ThirdParty_Fesl/ServiceHubImpl.cpp` | 24 | 5 | 4 | — (3P) | `0x43F530` |
| 15 | `src/Rendering/D3DDriver_Funcs.cpp` | 17 | 5 | 2 | 2 | `0x14200` |

*(Engine single-cluster multi-TU consolidations that bundle many adjacent `tu_map` TUs: `src/Conversation/Cutscene.cpp` [238 fns, 43 `tu_map` TUs], `src/Online/OnlineFeatures.cpp` [236 fns, 13 TUs], `src/Rendering/SpeedTreeForest.cpp` [109 fns, 5 TUs], `src/Game/CCCreature.cpp` [457 fns, 3 clusters], `src/GUI/DragonAgeGUISystem.cpp` [185 fns, 2 TUs].)*

---

## 5. Top 25 No-`/ORDER` Shift-Step Causes (by `|delta|`, `smart_non_stray`)

Across the Top 30 backbone shift jumps (`715,008 B` total `|delta|`), **three causes explain 86%**:
- **`internal_order_or_vc8_wave`:** 9 jumps = `196,336 B`
- **`centralized_template_file`:** 10 jumps = `188,640 B`
- **`merged_multi_tu_obj`:** 5 jumps = `109,904 B`
- **`library_boundary_or_thirdparty`:** 4 jumps = `73,328 B`
- **`misplaced_intervening_obj` / `comdat_or_size_delta`:** 2 jumps = `46,800 B`

| # | GOG Boundary | `delta` (B) | Shift (`prev -> cur`) | Root Cause | Owners (`prev -> cur`) & Intervening `.obj` / Mechanism |
|---:|---|---:|---:|---|---|
| 1 | `0x00668820->0x006688A0` | **`+36,448`** | `-14,096 -> +22,352` | `internal_order_or_vc8_wave` | `ScriptCommand.cpp` -> `ScriptCommand.cpp` (`ScriptCommand.cpp.obj(127)` VC8 wave block; 154/539 OOB) |
| 2 | `0x00412EB0->0x00413170` | **`+35,168`** | `-38,288 -> -3,120` | `missing_hdrstop` + `multi_tu` | `EclipseGame_Main.cpp` -> `AttributeIntText.cpp` (`AttributeIntText.cpp.obj(170)`: **35 leading COMDATs = 18,240 B**, missing `#pragma hdrstop`) |
| 3 | `0x006C2010->0x006C21C0` | **`+31,456`** | `+16,736 -> +48,192` | `centralized_template_file` | `CCCreature.cpp` -> `CameraRig.cpp` (**`Attribute.cpp.obj(753)`** monolithic template dump + `CCCreature.cpp.obj(77)`) |
| 4 | `0x006EACE0->0x006EAD00` | **`+26,448`** | `+22,512 -> +48,960` | `misplaced_intervening_obj` | `Input.cpp` -> `Journal.cpp` (stray annotation at `0x0064DBA0` + VC8 wave split in `Input.cpp`) |
| 5 | `0x00781F20->0x00781FE0` | **`+26,112`** | `+26,992 -> +53,104` | `centralized_template_file` | `OpenConsoleMessage.cpp` -> `OpenConsoleMessage.cpp` (`OpenConsoleMessage.cpp.obj(136)` — 284 message templates, 139/284 OOB) |
| 6 | `0x006E2FD0->0x006E9510` | **`-25,664`** | `+48,928 -> +23,264` | `internal_order_or_vc8_wave` | `Input.cpp` -> `Input.cpp` (paired wave jump with #4) |
| 7 | `0x0059E5F0->0x005A60D0` | **`-25,392`** | `+42,768 -> +17,376` | `internal_order_or_vc8_wave` | `XMLToGff4Converter.cpp` -> `XMLToGff4Converter.cpp` (41/67 VC8 wave OOB + stray at `0x0057A550`) |
| 8 | `0x00596820->0x00596830` | **`+25,120`** | `-25,936 -> -816` | `internal_order_or_vc8_wave` | `ModelHierarchyReader.cpp` -> `ModelHierarchyReader.cpp` (`ModelHierarchyReader.cpp.obj(16)` paired with #16) |
| 9 | `0x00621D30->0x00627D50` | **`-24,496`** | `+26,768 -> +2,272` | `merged_multi_tu_obj` | `LoadScreenshotInfoMessage.cpp` -> `AlertPool.cpp` (offset recovery after #10 `GUICommunityFeatures` + `Attribute` dump) |
| 10 | `0x006209B0->0x006209D0` | **`+24,320`** | `+2,528 -> +26,848` | `centralized_template_file` | `GUICommunityFeatures.cpp` -> `RetrieveAchievementListMessage.cpp` (`GUICommunityFeatures.cpp.obj(111)`, `Attribute.cpp.obj(22)`) |
| 11 | `0x0092F870->0x0092F920` | **`+21,536`** | `-28,384 -> -6,848` | `library_boundary_or_thirdparty` | `GFxEditTextCharacter.cpp` -> `GASString.cpp` (`GASTextFieldProto.cpp.obj(43)`, `GFxTextField.cpp.obj(33)` Scaleform multi-TU interleave) |
| 12 | `0x006194E0->0x00619550` | **`+20,784`** | `+2,912 -> +23,696` | `merged_multi_tu_obj` | `GUILogin.cpp` -> `DoLoginMessage.cpp` (`GUILogin.cpp.obj(88)`, `DoLoginMessage.cpp.obj(5)`) |
| 13 | `0x0061ABB0->0x0061FBA0` | **`-20,352`** | `+22,864 -> +2,512` | `comdat_or_size_delta` | `SetForwardingIdMessage.cpp` -> `DateTimeLocalization.cpp` (offset recovery after #12 `GUILogin.cpp` wave/split) |
| 14 | `0x00642B80->0x00642BA0` | **`+20,000`** | `+432 -> +20,432` | `centralized_template_file` | `GameModeController.cpp` -> `SaveGame.cpp` (**`ECDynArray.cpp.obj(206)`**, **`Attribute.cpp.obj(47)`** centralized template lumps) |
| 15 | `0x00939360->0x009394B0` | **`+20,000`** | `-16,352 -> +3,648` | `library_boundary_or_thirdparty` | `GFxAction.cpp` -> `GFxAction.cpp` (5 clusters, `0x3C4C20` span, 40/161 VC8 wave OOB, 6 `src_oob`) |
| 16 | `0x00590C80->0x00595A90` | **`-19,872`** | `-4,352 -> -24,224` | `internal_order_or_vc8_wave` | `ModelHierarchyReader.cpp` -> `ModelHierarchyReader.cpp` (paired with #8) |
| 17 | `0x0059D380->0x0059D440` | **`+17,872`** | `+26,992 -> +44,864` | `internal_order_or_vc8_wave` | `XMLToGff4Converter.cpp` -> `XMLToGff4Converter.cpp` (paired with #7/#20/#24) |
| 18 | `0x007345D0->0x007346E0` | **`+17,728`** | `+39,792 -> +57,520` | `merged_multi_tu_obj` | `GUICharGen.cpp` -> `CharGenResetCreatureMessage.cpp` (`GUICharGen.cpp.obj(78)` large TU wave/body displacement) |
| 19 | `0x0093DDF0->0x00943160` | **`-16,848`** | `+6,784 -> -10,064` | `centralized_template_file` | `GASEnvironment.cpp` -> `GASActionBuffer.cpp` (`GASActionBuffer.cpp.obj(8)`, `GFxLogBase.cpp.obj(7)` — 27/27 templates, `0x46A750` span) |
| 20 | `0x005A78E0->0x005AB820` | **`-16,176`** | `+15,248 -> -928` | `internal_order_or_vc8_wave` | `XMLToGff4Converter.cpp` -> `XMLToGff4Converter.cpp` (paired with #7/#17/#24) |
| 21 | `0x00576F40->0x00576FA0` | **`+15,696`** | `-9,376 -> +6,320` | `merged_multi_tu_obj` | `ObjectParams.cpp` -> `ConstructMorphMergeObjectTask.cpp` (`ConstructMorphMergeObjectTask.cpp.obj(110)`, `MaterialManager.cpp.obj(5)`) |
| 22 | `0x00669370->0x006693E0` | **`+15,408`** | `+21,056 -> +36,464` | `internal_order_or_vc8_wave` | `ScriptCommand.cpp` -> `ScriptCommand.cpp` (`ScriptCommand.cpp.obj(28)`, second wave jump in `ScriptCommand`) |
| 23 | `0x0095B880->0x0095BA40` | **`+15,248`** | `-14,352 -> +896` | `centralized_template_file` | `GFxMovieRoot.cpp` -> `WindInstance.cpp` (`GFxLoadQueueEntryMT.cpp.obj(26)`, `GHashTemplateInstantiations.cpp.obj(15)`) |
| 24 | `0x00599300->0x00599400` | **`+14,384`** | `+1,040 -> +15,424` | `internal_order_or_vc8_wave` | `XMLToGff4Converter.cpp` -> `XMLToGff4Converter.cpp` (`XMLToGff4Converter.cpp.obj(13)`) |
| 25 | `0x0092AB00->0x0092E220` | **`-14,064`** | `-14,288 -> -28,352` | `library_boundary_or_thirdparty` | `GFxEditTextCharacter.cpp` -> `GFxEditTextCharacter.cpp` (72/140 VC8 wave OOB, 4 `src_oob`, missing `hdrstop`) |

*(Notable #26–#30: `0x006A4860->0x006A48D0` `+13,968 B` `CCCreature -> Attribute.cpp`; `0x0059C740->0x0059D260` `+13,776 B` `XMLToGff4Converter -> StreamData` [`Attribute.cpp(22)`]; `0x006B2220->0x006B2320` `+13,760 B` `CCCreature` internal wave; `0x007178B0->0x00717BA0` `+13,504 B` `GUIBookback -> GameModeGUI` [`MessageFactoryRegistry.cpp(62)`]; `0x00438560->0x004386F0` `+13,408 B` `AchievementListTemplates.cpp`.)*

---

## 6. Top Misplaced `.obj` Files

### 6.1 Top 15 by Link-Order Rank Displacement (`our_rank - gog_rank`)

Most rank-displaced small `.obj` files are single-COMDAT/template/ICF-aliased TUs whose sole annotated function was won by an earlier `.obj` or folded via `/OPT:ICF`:

| # | File | Rank (`GOG -> Ours`, `diff`) | Fns | Clusters | Root Cause |
|---:|---|---|---:|---:|---|
| 1 | `src/Rendering/MaterialEffectParamTemp.cpp` | `1336 -> 127` (`-1209`) | 1 | 1 | Single COMDAT won by early `.obj`, `missing_hdrstop` |
| 2 | `src/Rendering/MaterialArtVector4f.cpp` | `1269 -> 374` (`-895`) | 1 | 1 | Single COMDAT won by early `.obj`, `missing_hdrstop` |
| 3 | `src/GUI/ScaleformMemoryAllocator.cpp` | `385 -> 1119` (`+734`) | 3 | 1 | `missing_hdrstop`, `vc8_wave(1/2)`, `icf_or_comdat_won(1/3)` |
| 4 | `src/Input/Entry.cpp` | `1190 -> 456` (`-734`) | 2 | 1 | `missing_hdrstop`, `icf_or_comdat_won(1/2)` |
| 5 | `src/ThirdParty_STL/STL_unit_02.cpp` | `674 -> 7` (`-667`) | 2 | 2 | `centralized_template(2/2, 0x15A090)`, `icf_or_comdat_won(1/2)` |
| 6 | `src/Data/AttributeLinkDefs.cpp` | `7 -> 665` (`+658`) | 1 | 1 | Single template/COMDAT displaced into `Attribute.cpp`, `missing_hdrstop` |
| 7 | `src/ThirdParty_PhysX/PhysX_unit_01.cpp` | `1134 -> 530` (`-604`) | 2 | 2 | `stray_annotation(@ 0x00597CF0)`, `icf_or_comdat_won(1/2)` |
| 8 | `src/AI/KDCreatureNode.cpp` | `720 -> 191` (`-529`) | 1 | 1 | Single COMDAT won by earlier `.obj` |
| 9 | `src/GameModes/GameModeDead.cpp` | `1251 -> 731` (`-520`) | 1 | 1 | `src_order_oob(3)` + ICF alias |
| 10 | `src/Core/ListQueue.cpp` | `706 -> 267` (`-439`) | 2 | 2 | `centralized_template(2/2, 0x183D50)`, `icf_or_comdat_won(1/2)` |
| 11 | `src/ThirdParty_STL/STL_unit_01.cpp` | `707 -> 279` (`-428`) | 4 | 4 | `centralized_template(4/4, 0x356670)`, `icf_or_comdat_won(3/4)` |
| 12 | `src/Messaging/GUIScreenMessageTypes.cpp` | `598 -> 1022` (`+424`) | 3 | 1 | Message template COMDATs won by `OpenConsoleMessage` / `MessageFactoryRegistry` |
| 13 | `src/Core/SafePointerNameMap.cpp` | `355 -> 772` (`+417`) | 1 | 1 | Single template COMDAT displaced, `missing_hdrstop` |
| 14 | `src/AI/AStarNodeMap.cpp` | `1550 -> 1191` (`-359`) | 2 | 2 | `centralized_template(2/2, 0x226E10)`, `icf_or_comdat_won(1/2)` |
| 15 | `src/World/IndoorStreamPolicy.cpp` | `568 -> 231` (`-337`) | 2 | 1 | `missing_hdrstop`, `icf_or_comdat_won(1/2)` |

### 6.2 Top 15 by Total Out-of-Order & Multi-Cluster Impact (`non_primary + in_file_oob`)

| # | File | Non-Primary | In-File OOB | Fns | Clusters | Root Cause |
|---:|---|---:|---:|---:|---:|---|
| 1 | `src/Data/Attribute.cpp` | **380** | **258** | 454 | 24 | `centralized_template(453/454, 0x4933B0)`, `vc8_wave(183/281)`, `icf/comdat(173)` |
| 2 | `src/Core/ECDynArray.cpp` | **91** | **72** | 123 | 23 | `centralized_template(123/123, 0x255F50)`, `vc8_wave(50/88)`, `icf/comdat(35)` |
| 3 | `src/Scripting/ScriptCommand.cpp` | 0 | **154** | 539 | 1 | `vc8_callgraph_wave(154/539)` (clean 1-to-1 TU, pure VC8 wave order!) |
| 4 | `src/Game/CCCreature.cpp` | 2 | **149** | 457 | 3 | `stray(@ 0x005066E0)`, `multi_tu(3 clusters)`, `vc8_wave(147/455)` |
| 5 | `src/Messaging/OpenConsoleMessage.cpp` | 3 | **139** | 284 | 3 | `centralized_template(278/284, 0x1F880)`, `vc8_wave(139/284)` |
| 6 | `src/Online/OnlineFeatures.cpp` | 0 | **97** | 236 | 1 | `multi_tu(13 TUs, 0x1B6C0)`, `vc8_wave(97/236)` |
| 7 | `src/Rendering/Object.cpp` | 1 | **83** | 222 | 2 | `stray(@ 0x0046C760)`, `src_oob(1)`, `vc8_wave(81/220)` |
| 8 | `src/Game/CCPlaceable.cpp` | 1 | **83** | 186 | 2 | `stray(@ 0x00610060)`, `vc8_wave(83/186)` |
| 9 | `src/GUI/DragonAgeGUISystem.cpp` | 0 | **79** | 185 | 1 | `multi_tu(2 TUs)`, `missing_hdrstop`, `vc8_wave(78/184)` |
| 10 | `src/World/CCArea.cpp` | 1 | **76** | 181 | 2 | `stray(@ 0x005CFC70)`, `missing_hdrstop`, `vc8_wave(75/180)` |
| 11 | `src/Messaging/MessageFactoryRegistry.cpp` | **68** | 7 | 111 | 14 | `centralized_template(111/111, 0x3745E0)`, `icf/comdat(42)` |
| 12 | `src/ThirdParty_Scaleform/GFxEditTextCharacter.cpp` | 1 | **72** | 140 | 2 | `multi_tu(2 clusters, 0x4F7F0)`, `missing_hdrstop`, `src_oob(4)`, `vc8_wave(72/140)` |
| 13 | `src/Conversation/Cutscene.cpp` | 0 | **72** | 238 | 1 | `multi_tu(43 TUs, 0x13770)`, `src_oob(2)`, `vc8_wave(72/238)` |
| 14 | `src/ThirdParty_Scaleform/GFxMovieRoot.cpp` | 10 | **59** | 172 | 5 | `multi_tu(5 clusters, 0x57E90)`, `missing_hdrstop`, `src_oob(2)`, `vc8_wave(59/172)` |
| 15 | `src/Game/CCObject.cpp` | 0 | **64** | 180 | 1 | `vc8_callgraph_wave(61/177)`, `icf/comdat(3)` |

---

## 7. Concrete Step-by-Step Roadmap: `35` -> `1,000` -> `10,000` -> `25,000+` Exact VAs (Zero `/ORDER`)

Every step below is verified after each batch with `python tools/link/no_order_audit.py` (15 s/strategy), `python tools/link/gate_all.py`, and `python tools/lint.py --strict`.

### Milestone 1: `35` -> `1,000+` Exact VAs (Prefix Lock-In through `0x00451780` + CRT/NxuStream2 Island)

**Target regions:** `Main/Core/App` (`0x00401000..0x00416D60`, 452 GOG fns) + `Early Scaleform + Fesl + DirtySDK` (`0x00416D60..0x00451780`, 1,749 GOG fns, `-176 B` internal drift, **`471` already in `runs >= 16`**) + `LogitechLCD + NxuStream2 + libcpmt + libcmt` (`0x00897440..0x00909000`, **`1,235` lib COMDATs already in `runs >= 16`** at `-288 B..-592 B`).

1. **Fix the `0x00401150` prefix break in `src/Core/DAThreadManager.cpp` (`-1,520 B`):**
   Restore the exact first-use STL instantiations (`std::copy<Elem12*>`, `std::_Uninit_fill_n`, `std::string` COMDATs at `0x00401150..0x0040173F`) via `CorePCH.h` / original header order so `DAThreadManager.cpp.obj` emits `0x00401000..0x00401BD0` with `0 B` drift.
   *Expected gain:* Contiguous prefix extends from `9` fns (`336 B`) -> `~40+` fns (`3 KB`).
2. **Eliminate the `#2` global shift jump (`+35,168 B` at `0x00413170`) & Top 50 missing-`hdrstop` leading COMDATs (`32,128 B`):**
   Add `#pragma hdrstop` (and PCH) to `src/Data/AttributeIntText.cpp` (`35` leading COMDATs = **`18,240 B`**!), `src/World/RenderableSortInstantiations.cpp` (`3,616 B`), `src/Core/HashMapUIntToString.cpp` (`1,152 B`), `src/Tools/SliderRangeMap.cpp` (`944 B`), `src/ThirdParty_LogitechLCD/CLCDCollection.cpp` (`864 B`), `src/Rendering/CD3DEnumeration.cpp` (`816 B`), and the remaining 44 leading-COMDAT TUs.
   *Expected gain:* Collapses the `-38,288 -> -3,120 B` cliff at the end of `Main/Core/App` and cleans 50 `.obj` entry boundaries in one mechanical sweep.
3. **Lock `Main/Core/App` (`0x00401000..0x00416D60`) to `0 B` net exit shift:**
   Clean the 4 remaining boundary TUs in `0x00401BD0..0x00416D60` (`src/Core/TaskRunInline.cpp`, `src/GUI/IGUISystem.cpp`, `src/App/UpdateSplashScreenTask.cpp`, `src/App/EclipseGame_Main.cpp` — moving stray `std::wstring`/template instantiations and fixing `GAcquireInterface::vector deleting destructor` `-96 B` at `0x00401CE0` from `diff-w17.json`).
   *Expected gain:* **Exits `0x00416D60` at `0 B` shift -> immediately unlocks `~190` `Main/Core/App` fns + `471` already-lockstep `Early Scaleform + Fesl + DirtySDK` fns** (`ProtoUpnp` 96 + `TagField` 80 + Fesl runs).
4. **Clean `Early Scaleform + Fesl + DirtySDK` (`0x00416D60..0x00451780`) to `0 B` net shift:**
   Dissolve `src/ThirdParty_Fesl/AchievementListTemplates.cpp` (jump `#30`, `+13,408 B`), split `src/ThirdParty_Fesl/ServiceHubImpl.cpp` (4 clusters) & `DefaultConnectionManager.cpp` (2 clusters), and remove early strays from `src/ThirdParty_Scaleform/GThreads.cpp` / `GBufferedFile.cpp` / `GFxSprite.cpp`.
   *Expected gain:* **Milestone 1 achieved: `1,200–1,600+` exact VAs** (contiguous prefix reaching `0x00451780`), with **`1,235` additional `libcmt/nxustream2/libcpmt` VAs** ready to snap as soon as upstream shift crosses `0 B`.

---

### Milestone 2: `1,000` -> `10,000+` Exact VAs (Dissolve Centralized Templates, Split Multi-TUs, Zero `+2,128 B` Residual)

**Core insight:** A TU whose *internal* functions are VC8-wave-reordered still preserves exact VAs for every *downstream* TU as long as its **total `.obj` size and COMDAT ownership match GOG**. Therefore, dissolving centralized template lumps, fixing `.obj` boundaries, and zeroing the `+2,128 B` `.text` residual unlocks all **`489` already-clean-in-order TUs + `11,682` annotated (`13,036` combined) `runs >= 4` lockstep functions** — crossing **10,000+ exact VAs** *before* solving the full VC8 call-graph wave tail!

5. **Dissolve the Top 15 Centralized Template Holding Files (`1,400+` of `1,827` template-holding fns; `10` of Top 30 shift jumps = `188,640 B` `|delta|`):**
   Move explicit instantiations back to header-inline definitions (per `dev/translation-units.md` §4) so VC8 emits each COMDAT in its original first-user `.obj`:
   - Wave A (biggest shift killers): `src/Data/Attribute.cpp` (454 fns, 24 clusters — eliminates `#3` `+31,456 B`, `#10` `+24,320 B`, `#26` `+13,968 B`, `#27` `+13,776 B`), `src/Core/ECDynArray.cpp` (123 fns, 23 clusters — eliminates `#14` `+20,000 B`), `src/Messaging/OpenConsoleMessage.cpp` (284 fns — eliminates `#5` `+26,112 B`), `src/Messaging/MessageFactoryRegistry.cpp` (111 fns — eliminates `#29` `+13,504 B`).
   - Wave B: `ECDynArrayInstantiations.cpp` (80), `Data/TemplateInstantiations.cpp` (49), `PointerArrayMemberIteratorImpl.cpp` (48), `ECDynArray_Graphics.cpp` (46), `SmartDataConversions.cpp` (45), `Rendering/Array.cpp` (38), `GHashTemplateInstantiations.cpp` (34 — eliminates `#23` `+15,248 B`), `GFxLogBase.cpp` (27 — eliminates `#19` `-16,848 B`), `STL_unit_01/02.cpp`, `ContainerLinkDefsD*.cpp`, and the remaining 45 small template files.
   *Expected gain:* Removes `+188 KB` of mid-stream COMDAT lumps and restores `~1,800` COMDATs to their true first-user TUs -> **`+2,500–3,500` exact VAs**.
6. **Purge Stray Annotations (`93` pure stray TUs + `90` multi-TU strays) & Fix Top 30 Rank-Displaced `.obj`s:**
   Move each stray header-inline/template annotation out of its wrong `.cpp` into its true header or owning TU (starting with `CCCreature.cpp`, `Object.cpp`, `CCPlaceable.cpp`, `CCArea.cpp`, `Journal.cpp`, `XMLToGff4Converter.cpp`, `PhysX_unit_01.cpp`, `MaterialEffectParamTemp.cpp`, `MaterialArtVector4f.cpp`, `ScaleformMemoryAllocator.cpp`, `Entry.cpp`, `AttributeLinkDefs.cpp`, `KDCreatureNode.cpp`, `GameModeDead.cpp`).
   *Expected gain:* Cuts rank-misplaced `.obj`s from `1,422` to `< 300`, aligns `smart_non_stray` and `median_va` into a single stable `.obj` order -> **`+1,500–2,000` exact VAs**.
7. **Split the `265` Merged Multi-TU Files & Re-Merge the `169` Split-TU Fragments (`tu_map.py` / `tu_restore.py`):**
   - **Priority 1 — Scaleform multi-TUs (biggest cluster splits):** `GFxTextDocView.cpp` (5 cl), `GASValue.cpp` (3 cl), `GFxASCharacter.cpp` (3 cl), `GFxTextLineBuffer.cpp` (4 cl), `GFxMovieRoot.cpp` (5 cl), `GFxTextFormat.cpp` (4 cl), `GASObject.cpp` (5 cl), `GFxCharacter.cpp` (2 cl), `GFxAction.cpp` (5 cl — `#15` `+20,000 B`), `GASString.cpp` (3 cl), `GFxStyledText.cpp` (2 cl), `GFxEditTextCharacter.cpp` (`#11` `+21,536 B`, `#25` `-14,064 B`).
   - **Priority 2 — High-impact Engine multi-TUs:** `OnlineFeatures.cpp` (13 TUs), `Cutscene.cpp` (43 TUs), `GUILogin.cpp` (`#12` `+20,784 B`), `GUICommunityFeatures.cpp` (`#10`), `GUICharGen.cpp` (`#18` `+17,728 B`), `ConstructMorphMergeObjectTask.cpp` (`#21` `+15,696 B`), `DragonAgeGUISystem.cpp`, `SpeedTreeForest.cpp`, `Math.cpp`, `LookAt.cpp`, `D3DDriver_Funcs.cpp`.
   - **Priority 3 — Re-merge `169` split-TU fragments (`2,556` fns)** back into their single GOG `tu_map` objects via `tools/tu_restore.py`.
   *Expected gain:* Eliminates inter-TU holes and artificial `.obj` boundaries across `Renderer`, `Game/World/GUI`, `Anim/Physics`, and `Scaleform` -> **`+3,000–4,000` exact VAs**.
8. **Complete `#pragma hdrstop` + Subsystem PCH Rollout (`952` TUs) & Zero the Final `+2,128 B` `.text` Residual:**
   Extend Wave 18's `CorePCH.h` rollout across `Rendering`, `Game`, `World`, `GUI`, `Data`, `Scaleform`, and `Fesl` so every TU has uniform `#pragma hdrstop` COMDAT placement; resolve the final `6` COMDAT diffs + `2` vfslot diffs in `diff-w17.json` (`GAcquireInterface`, `PNGFileAccess`, `std::wstring::operator[]`, `ECString` ctor, `basic_string::_Copy`) and extract the final 7 late `LIBCMT` members (`1,056 B`).
   *Expected gain:* Zeroes global `.text` size residual (`+2,128 B -> 0 B`) and snaps the `1,235` `NxuStream2/libcpmt/libcmt` lockstep library functions + clean engine bands -> **Milestone 2 achieved: `10,000–13,500+` exact VAs** without `/ORDER`!

---

### Milestone 3: `10,000` -> `25,000+` Exact VAs (VC8 `c2.dll` Call-Graph Wave Order & `.text$x/.yc/.yd`)

Once 1-to-1 TU fidelity and COMDAT ownership are solved, the final barrier between `~13K` and `25,000+` is **intra-TU function emission order** (`5,494` VC8 `c2.dll` call-graph wave OOB functions + `140` source-order inversions + `375` `.text$x/.yc/.yd` annotated functions).

9. **Fix All `140` Source-Order Inversions (`src_oob`) & Top 50 VC8 `c2.dll` Wave-OOB TUs (`2,486 / 5,494` = `45.2%`):**
   - Fix all `140` `src_oob` inversions first (e.g., `GFxAction.cpp`: 6, `GameModeDialog.cpp`: 6, `GFxEditTextCharacter.cpp`: 4, `GameModeDead.cpp`: 3, `GameModeExplore.cpp`: 3, `Cutscene.cpp`: 2, `ValueRef.cpp`: 2) — purely mechanical function reordering.
   - Align VC8 `c2.dll` bottom-up call-graph waves (matching original inline-vs-out-of-line helper boundaries, header-inline visibility, and function definition order so `c2.dll` emits the same SCC wave order as GOG) in the **Top 50 largest wave-OOB TUs**, led by:
     - `ScriptCommand.cpp` (`154` OOB — eliminates `#1` `+36,448 B` and `#22` `+15,408 B`!), `CCCreature.cpp` (`147` OOB), `OnlineFeatures.cpp` (`97`), `CCPlaceable.cpp` (`83`), `Object.cpp` (`81`), `DragonAgeGUISystem.cpp` (`78`), `CCArea.cpp` (`75`), `Cutscene.cpp` (`72`), `GFxEditTextCharacter.cpp` (`72`), `CCObject.cpp` (`61`), `GFxMovieRoot.cpp` (`59`), `ValueRef.cpp` (`58`), `GameModeExplore.cpp` (`57`), `ModelHierarchyReader.cpp` (`#8` `+25,120 B`, `#16` `-19,872 B`), `XMLToGff4Converter.cpp` (`#7`/`#17`/`#20`/`#24`), `Input.cpp` (`#4`/`#6`), `GameModeDialog.cpp` (`45`), `SpeedTreeForest.cpp` (`43`), `DefaultConnectionManager.cpp` (`43`), `Journal.cpp` (`40`).
   *Expected gain:* Eliminates all 9 remaining Top-30 internal-wave shift jumps (`196,336 B` `|delta|`) and locks **`+5,000–7,000`** intra-TU exact VAs -> **`16,000–20,000+` exact VAs**.
10. **Sweep Remaining Wave-OOB TUs (Ranks 51–200 = `1,640` OOB fns -> `75.1%` cumulative, then long tail `1,368` fns) + `.text$x`/`.text$yc`/`.text$yd` Parity:**
    - Automate per-TU wave-order verification (`coff_wave_oob == 0`) inside `no_order_audit.py` / CI as a per-TU regression gate for every clean 1-to-1 TU.
    - Close remaining `676` ICF/COMDAT-ownership tie-breakers by matching exact original `.vcproj` / static-`.lib` link order (replacing heuristic `smart_non_stray` / `median_va` sorting with a checked-in exact original `.obj` link manifest once all `1,730` engine TUs are 1-to-1).
    - Match `.text$x` EH-handler ICF folding and `.text$yc`/`.text$yd` dynamic initializer ordering (`375` annotated fns, currently `-352 B` net delta).
    *Expected gain:* **Milestone 3 achieved: `25,000+` / `25,211` (`>99%`) annotated functions at exact GOG VAs (`delta == 0`) with ZERO `/ORDER`!**

---

## 8. Reproducing This Audit

```powershell
# Run full 5-strategy No-/ORDER audit against prebuilt plain objs (read-only)
python tools/link/no_order_audit.py `
    --objs build/link/plain `
    --out build/no-order-audit `
    --top 30

# Fast single-strategy iteration (~15 seconds)
python tools/link/no_order_audit.py `
    --objs build/link/plain `
    --strategies smart_non_stray `
    --out build/no-order-audit
```

---

## 9. Progress: leading COMDATs are split objects, not missing `hdrstop` (w21, 2026-12-05)

`#pragma hdrstop` / PCH does not change which COMDATs a unit emits (`AttributeIntText.cpp` emitted the same ones after
its DataPCH migration). A unit's leading COMDATs are the templates it is the first in link order to use; they are
wrong only where the exe puts them in another object. Cause and fix, measured with `no_order_audit.py --strategies
smart_non_stray` on the same plain build:

- `0x00413170` cliff: `String::TextToInt`/`IntToText` (0x00413170/0x00413220) are the only callers of
  `operator>>(int &)` 0x004110F0 and `operator<<(long)` 0x00410F90 below 0x004EAC33/0x0073B0A0, and those sit inside
  the `EclipseGame` object, before `EclipseGame::Update` 0x00412EB0 (also the `num_put`/`num_get` members and the
  wstringstream constructor 0x00412D80). So the two functions, `Attribute<int>::GetText` 0x00413430,
  `UpdateTask::Execute` 0x00413310 and `HashMapUIntToString::TryInsert` 0x00412E20 belong to that object
  (`tu_map.py` cut it at 0x00412E20 by key). Moved into `src/App/EclipseGame_Main.cpp`; `AttributeIntText.cpp`,
  `UpdateTask.cpp`, `HashMapUIntToString.cpp` deleted. GetText needs `Attribute<int>::Get` as the file's
  `inline __declspec(noinline)` specialization (as for `<bool>`); its dummy caller is gone (a non-inline
  specialization is always emitted). The object now emits the wstringstream COMDATs right after
  `ProcessCommandIni`, where the exe has `~basic_stringstream` 0x00405E10.
- `SliderRangeMap.cpp` (0x006F8960, 0x006F89F0) sits between `DebugOptions::GetSliderRange` and `DebugOptions::DebugOptions`:
  merged into `src/Tools/DebugOptions.cpp`; 0x006F87A0..0x006F9CE0 now move in lockstep.
- `RenderableSortInstantiations.cpp`: the two `ECDynArray::Sort` instances (0x0045C5E0, 0x0045C650) have one caller,
  `EclipseUmbraCommander::FlushQueries` 0x0045C7C0, whose file already instantiates them; now named annotations there,
  holding file deleted.

| Metric (smart_non_stray) | before | after |
|---|---:|---:|
| leading COMDATs (all objs) | 216 / 39,376 B | 166 / 14,128 B |
| shift jump at 0x00413170 | +35,152 B | +7,696 B (VC8 emits `Update`/`Execute` before the stream COMDATs; the exe after) |
| exact VAs / in_order / runs>=16 | 11 / 17,024 / 3,723 | 12 / 17,030 / 3,809 |
| misplaced_rank objs | 1,554 | 1,487 |

What remains: most of the remaining 14,128 B are COMDATs the exe also has right before the unit (CD3DEnumeration's
`vector<unsigned int>` members, InputMapper's map/`_Fill`, HeadPreset's vector, ModelPlacement's vector). The
EclipseGame object's other tail members (`ECHashMap::Insert` 0x00413100, the `Attribute<ECHashMap, NamedMemberLookup>`
members 0x00413370..0x00413630, `Attribute<int>::SetFromText`/`GetTextInto`) still sit in template holding files
(Core/Data `TemplateInstantiations.cpp`, `Attribute.cpp`, `AttributeMemberLookup.cpp`); `ValueRef.cpp`'s
0x0045B0F0..0x0045C190 are interleaved with the sort helpers and are probably `EclipseUmbraCommander`'s object too.

Checks: daocheck 81/81 (`EclipseGame_Main.cpp`), 6/6 (`DebugOptions.cpp`), 6/6 (`EclipseUmbraCommander.cpp`); measuring
link 25,221 identical / 16 equivalent / 9 differs and name_splits 3, the same 9 functions and 3 splits as the base
(x87 functions in Quaternion, CProjectile, Store, Floaty, JointPrototype, Object, ObjectNodeEmitter, XMLToGff4Converter).

## 10. Progress: `0x00401000` prefix (`DAThreadManager.cpp`, 2026-12-05)

Measured with `python tools/link/no_order_audit.py --objs build/link/plain --strategies smart_non_stray` (libobjs and
tu map of `agy/addr-parity`). Before: the CorePCH rollout had cut the prefix to **0 functions** (VC8 emitted the
`std::bad_alloc` COMDATs ahead of `DAThreadManager::DAThreadManager`, `+96 B` at `0x00401000`); the object ended
`-2,176 B` short (`RequestExit` `0x00401BD0` at `0x004013B0`). After: **7 functions / 192 B** exact
(`0x00401000..0x004010A0`), 9 exact VAs in total, and the object ends only `-160 B` short (`RequestExit` at `0x00401B30`).

- **What the original object instantiated.** The STL block `0x00401150..0x0040173F` and the tail
  `0x004019D0..0x00401BCF` is the instantiation chain of `ECBase::ECDynArray<Gff4::Template>::s_default`
  (`0x00C1D050`): its dynamic initializer is the exe's first `.text$yc` entry (`0x00ACE0C0`: `ECDynArray<Gff4::Field>(0)`
  on `+0x10`, `atexit(0x00AD51B0)`, the first `.text$yd` entry), and it pulls in `Template`/`ECDynArray<Field>`
  construction and destruction, `vector<Field>` `resize`/`erase`/`_Insert_n`/`_Uninit_fill_n`/`_Buy`, the `_Xlen`
  throw (`std::string(const char*)`, `assign` x3, `_Grow`, `_Copy`, `_Tidy`, `logic_error`/`length_error` constructors,
  copy constructors and deleting destructor, the `"vector<T> too long"` string right after the object's strings in
  `.rdata`) and `_Allocate`'s `std::bad_alloc`. The EA 1.05 build keeps more of the same chain inside this object
  (`ECDynArray<Field>(unsigned)`, `vector<Field>::resize`, `Template::~Template`, `_Allocate<char>`). With the
  instantiation in the unit our link also puts the initializer and its atexit destructor first in `.text$yc` and
  `.text$yd`, as in the exe. VC8 instantiates a class-template static data member with its dynamic initializer
  whenever any compiled function body, even an unused inline one, names it; a `/Yu` unit does not emit what its
  precompiled header instantiated, so with its headers precompiled the original named it in the unit's own text. The unit now names it with an
  explicit instantiation (replacing the `_Allocate<Thread*>` instantiation that only stood for `std::bad_alloc`).
- **Header placement.** `DAThreadManager.cpp` is back on `#pragma hdrstop` over its include block instead of
  `PCH/CorePCH.h`: compiling the non-CorePCH headers in the unit puts the `std::bad_alloc` COMDATs first.
- **Next divergence `0x004010C0` (`+96 B`): ICF survivors.** Our object keeps `std::_Allocate<char>` at `0x004010A0`
  (folded with `OnlineFeatures`' `_Allocate<unsigned char>`); the exe keeps that fold class at `0x00475240` in
  `OnlineFeatures`' object. Likewise `logic_error::what` (exe `0x00406270`), `ECDynArray<Field>(unsigned)` (exe
  `0x008676D0`), `vector<Field>::resize` (`0x00826110`), `_Insert_n` (`0x008913E0`) and `Template::~Template`
  (`0x00481CE0`) sit in later objects in GOG but inside this object in EA 1.05, and in ours. The same sources give
  different fold survivors in the two retail builds, so this is the GOG link's ICF tie-break, not a source shape;
  the exe also keeps `std::copy<Elem12*>`, `_Uninit_fill_n`, `string::erase` and `wmemset` here where ours drops or folds
  them elsewhere. `wmemset` (`0x00401B90`, its only caller `ECString::AssignUtf8`) means the original object called it
  from code the link removed; no source shape for it is known.
- **Further down (unchanged, for the next step):** `-48 B` at `0x00401C50` (`TaskRunInline.cpp`: being edited
  elsewhere for the `0x00401CE0` vfslot fix); `+32 B` at `0x00401D70` (`Attribute.cpp` owns `IAttribute`'s destructor);
  `+1,344 B` at `0x00401E90` in `IGUISystem.cpp`: `MakeIGUISystem` (`new IGUISystem()`, annotated as
  `0x00401E20 ~IGUISystem`) is not an original function, and its inlined constructor emits the
  `Attribute<int>`/`Attribute<ECString>` vtables and every virtual of both (the exe's object 0x00401DB0..0x00401ED0 has
  only `StaticClassIdPtr`, `GetClassInfo`, `~IGUISystem`, `SceneIdByName`, the deleting destructor and
  `LocString::operator=`).

## 11. Progress: `src/Game` units restored (w22, 2026-12-05)

Measured with `no_order_audit.py --strategies smart_non_stray` on the full plain build of this branch's base and after
(base link needs a definition of `std::list<void *>::insert`/`_Incsize`, which no object of this base emits:
`STL_unit_01.cpp` references them; the measuring link reports them as the 2 `undefined` name splits above the
3 known ones. The audit was run with a measure-only object instantiating `std::list<void *>`, outside `src/`.)

- `CreatureAbilities` object `0x00629F90..0x0062EA80`: `AbilityChains.cpp` interleaves with it, merged.
- `CCCreature` object `0x0069E480..0x006C21C0` (tu_map cuts it into ~25 pieces at header-inline COMDATs): the
  stray `TintBlock::operator=`, `MoveUpdateFrame::MoveUpdateFrame`, `StringPairEntry::operator=`,
  `CCItem::IsDroppableByte`, `CombatTreeSetRecord::CombatTreeSetRecord` and `CAppearance::LoadFromCreatureTemplate`
  moved in, by function only (merging `CAppearance.cpp`'s preamble into the unit breaks it with C2908).
  `CCCreaturePerceivedGroup.cpp` and `CCCreatureTextHelpers.cpp` stay apart for the reasons their heads give.
- `CCParty` object `0x0062EA80..0x0063BF60`: `CCPartyBar.cpp`, `CCPartyLoad.cpp`, `PartyMemberApproval.cpp`,
  `Game/TemplateInstantiations.cpp`, `ItemIteratorHandle::GetLocation` and the stray `CCCreature::GetLevel` merged.
  `CCParty::WriteToSave` (0x006343A0) stays in `CCPartyWriteToSave.cpp`: merged, VC8 drops its `and esp,-8`
  aligned frame (2281 bytes differ).
- `CCObjectCommandQueue.cpp` takes `SubActionPool.cpp` and `CCObjectCommands.cpp` (interleaved in
  `0x0073C5E0..0x0073D4E0`); `CSSubActionHandler.cpp` takes `SubActionPoolLifecycle.cpp` (`ChunkPool<SubAction>`).
  `CooldownEntry.cpp` still does not merge into `CCCreatureStats.cpp` (11 functions lose their match).
- `ECDynArray<Attribute<int>>::RemoveAt` (0x00755EB0) moved into `CCPlaceable.cpp` before its caller; `CCItem.cpp`
  and its `g_emit` member-pointer global are gone (`CCItem::s_classInfo` is defined after `CCPlaceable::s_classInfo`).

| `src/Game` (smart_non_stray) | before | after |
|---|---:|---:|
| files / annotated fns | 68 / 2,268 | 57 / 2,268 |
| in-file OOB (vc8 wave) | 556 (547) | 550 (541) |
| non-primary fns / stray-classified files | 12 / 9 | 6 / 6 |
| rank-misplaced objs | 59 | 52 |

Whole program: exact VAs 11 -> 15, in_order 17,328 -> 17,342, runs>=16 4,105 -> 3,980. The runs drop is not in
`src/Game`'s region (Game/World/GUI/Scripting rose 1,707 -> 1,721); the two maps already differ at `0x004010A0`
in which ICF copies survive (`_Allocate<unsigned char>`, `_Copy_opt<EmitterAttachmentShape>`), a link-wide
tie-break that moves with the object count.

Left (cross-folder or not by source order): `SoundSetData::Contains` 0x005066E0 (MaterialPass object),
`vector<unsigned>::resize` 0x00610060 (DragonAgeGUISystem), `Journal::SetStoryPlot` 0x0064DBA0 (between
GameModePregame and ScriptCommandCore), `CommandPool.cpp` (all three in ScriptCommand's object),
`vector<Elem8>::operator=` 0x004E7DE0 (NameEntryPool), `CCObjectPath.cpp`/`Game/FreeFunctions.cpp` (CCAreaPathing's
object), `GuiAbilityRecords` (2, inside CreatureAbilities' object), and `SoundEmitter`, `SoundPlayParams`,
`StringHandlePair`, `SyncAlign`, `CollisionOutputParameter`, `PartLookAtController`, `CreaturePoolRef`,
`SwitchWeaponSetMessage`, `EffectGUIInfo` functions inside the CCCreature object. ICF folds stay where they are
(`CAppearance::SetUnk54` 0x00424090, `CGameEffect::SetInvalidWord` 0x00424030).

**VC8 emission order inside a unit (measured with minimal units under `/O2 /Gy`).** c1 hands c2 the unit's
functions in source order (header-inline and compiler-made ones where they are first needed: `??_G`/thunks and an
inline virtual destructor after the constructor that emits the vftable), implicit template instances after all of
them. c2 then makes passes over that list: each pass emits, in list order, every function whose callees (direct
calls and address references to functions the unit defines, outside its own strongly connected component) are
already emitted, counting ones emitted earlier in the same pass. So an object reads [pass-1 functions][pass-1
template instances][pass-2 functions][pass-2 instances]...; a function is deferred only by a callee defined later
or by a template instance. `CCCreature.cpp`'s object has 12 such passes, GOG's about 24, and GOG puts template
blocks between ordinary functions that call none of them (`PlaySoundSetVoice` 0x0069FE50 after the block at
0x0069FAB0), so the exe's template instances enter c1's list earlier than "end of unit" (instantiation inside the
precompiled header's region is the likely cause). Explicit `template <> inline __declspec(noinline)` specializations
are ordinary functions at their source position. Our wave OOB mostly comes from functions that are deferred more
than in the exe (Journal: `GetActivePlotName` 0x006EB4C0 waits for `Attribute<JournalEntry*>::Get`, emitted late
as an instance): source order alone cannot lower a function's pass, only raise it; the fix is matching which
helpers are instances, specializations or inline, per unit.

## 12. Progress: World/AI units (w22, 2026-12-05)

Measured with `no_order_audit.py --strategies smart_non_stray` on this branch's plain build (libobjs of
`claude/addr-parity`; a measurement-only object defining `std::list<void *>::_Incsize`/`insert` was added to the audit
objects because this base still has the `STL_unit_01` link break fixed upstream in `a00f23902d`).

Restored (all 0 bytes differ, daocheck of every touched file):

- CCArea object `0x0067A050..0x0068CBD0`: `vector<unsigned int>::size` 0x0067D390, `Map<RoomDoorKey,...>::TryFind`
  0x0067FC80 / `~Map` 0x00688C70 and `WStringMap<float>::WStringMap` 0x00686080 sit inside it and CCArea's code calls
  them out of line; their holding files (`AI/KDCreatureNode.cpp`, `World/RoomDoorMap.cpp`,
  `World/TemplateInstantiations.cpp` with its local `GameObject` copy and dummy emitter) are folded into `CCArea.cpp`.
- `MovementPath::HasPathSearch` 0x0073D6E0 (between `CCArea::CreatureContactTest` and `VisitCreatures_NoOp`; only
  caller `CCObject::RequestPath` 0x0073EA80 in the same object) moves to `World/CCAreaPathing.cpp`.
- `World/CCTriggerTrap.cpp` and `CCTriggerAreaTransition.cpp` (DefineSaveStruct/RegisterSaveStruct of all six trigger
  classes, 0x0079B840..0x0079BD10, right after `CCTrigger::SetLocation`) re-merged into `World/CCTrigger.cpp`.

| Metric (smart_non_stray) | before | after |
|---|---:|---:|
| in_order / runs>=16 / combined runs>=16 | 17,317 / 4,145 / 5,654 | 17,325 / 4,184 / 5,742 |
| exact VAs (27 of the 31 accidental) | 31 | 28 |
| World+AI objects / sum of in-file OOB / sum of rank displacement | 67 / 243 / 249 | 62 / 248 / 131 |
| leading COMDATs (all objs) | 156 / 12,448 B | 185 / 14,992 B (the deleted holding files' `list<unsigned int>` etc. COMDATs now lead `Audio/CCTrigger.cpp`, `CutscenePlayer.cpp`, `InputMapper.cpp`) |

CCTrigger's OOB grows 9 -> 15: the merged save-struct functions are emitted in a later wave (below).

VC8 emission order (scratch experiments, game flags): c2 compiles functions in source order but defers one whose
same-unit callee (or inlined body) is not compiled yet; deferred functions come out in later passes, each pass in
source order. Implicit template instances (also inlined ones, also members named by an explicit instantiation, also
with the template explicitly instantiated in a `/Yc` header) are generated at the end of the unit, so every caller of
a template is deferred behind them. GOG has no forward call inside the CCArea object (callees always at lower
addresses) but interleaves the template instances with their users (`std::_Med3` 0x0067BDD0, `_Sort` 0x00680C00
among CCArea's functions); our compile puts them in blocks between passes. No flag tried changes this (`/Z7`, `/Zi`,
`/Yd`, `/Ob2`, `/Gm`, PCH with explicit instantiations, a 2,000-function unit), and moving a function in the source
cannot change its pass while it already follows its callees. So CCArea's 77 in-file OOB is not a source-order
inversion; the mechanism that let the original emit template instances early is open.

Evidence found, not applied (outside src/World and src/AI):

- EclipseUmbraCommander object is `0x0045AFE0..0x0045D080`: `src/Rendering/ValueRef.cpp`'s `GetMinOfLimits`
  (only caller `EclipseUmbraCommander::command`), `GetViewState`, `ShutdownUmbra`, `Vector4f::DistanceSquared`, both
  distance comparators, `ResolveUmbraDepthPassIds`, `InitUmbra`, `EclipseUmbraCommander::DrawVisible` /
  `DrawVisibleOnDirectDriver` and `SetDepthPassColorWrite` belong to it, as do the `.bss` block
  `g_umbraSubmissionQueue` 0x00C1EBF0 .. `g_viewState` 0x00C1EC00 (with its initializer 0x00ACE730) now defined in
  `ValueRef.cpp`, `LightManagerDefault.cpp` and `SpeedTreeForest.cpp`.
- `PartyTactics::StaticClassInfo` 0x007AC3E0 cannot join `PartyTacticEntry.cpp` before `RegisterClass` 0x007B0EC0:
  with the body visible VC8 drops the `mov ecx, esi` before `SmartObject::RegisterClass`, so the original's
  RegisterClass did not see it compiled. The Preset message classes' GetType/InitType/Create/Clone/GetName
  (0x007AC020..0x007ACCA0, `src/Messaging`) sit inside this object.
- `CCModule.cpp` instantiates 8 `ECDynArray<T>::s_default` statics (`TagIndexEntry`, `WStringMap<int>`, `ECString`,
  `Resources`, four `Attribute` types) that GOG's unit does not (0 zero `.CRT$XCU` slots with 1 ordinary
  initializer): consistent with the original's precompiled header having instantiated them (a `/Yu` unit does not
  emit those).
- `src/Audio/CCTrigger.cpp`, `CCTriggerAudioReverb.cpp`, `CCTriggerAudioMusicVolume.cpp`, `CCTriggerAudioVolume.cpp`
  are fragments of the `World/CCTrigger.cpp` object (0x0079A450..0x0079B6B0, interleaved with its classes).

## 13. Progress: GameModes / Camera / Conversation / Save / Tools units (w22, 2026-12-05)

Restored (each moved function daochecked; manifest 25,234 / 25,248 matched before and after, no match lost):

- **ccutscene** (`.\ccutscene.cpp`, 0x007CCD70..0x007E45E0): `CutscenePlayer.cpp` (tu_map's cut at 0x007E0D20) merged back
  into `Cutscene.cpp`. One object: the `vector<BindRecord>` COMDATs the tail uses sit in the head's range, and the tail's
  `s_followerAniHackEntries` initializer (0x00AD3290) and `.bss` (0x00C38E08/0x00C38E10) come before the head's
  (0x00AD3300/0x00AD3320, 0x00C38ED4/0x00C38EEC). Within the object the exe calls two different `ECDynArray` ctor /
  `push_back` copies for `Actor::crustActorIds` and `CutscenePlayer::usedObjectIds`, so their element types differ:
  `usedObjectIds` is `ECDynArray<int>`.
- **GameModeDead**: the `src/GameModes` fragment (s_classInfo, the four `Map<int, LocString>` statics right after
  `StaticClassInfo::s_guard` 0x00C377D8, vf78) merged into `src/Camera/GameModeDead.cpp`.
- **GameModeDialog**: `ConversationData::SetTextAndHasVO` 0x0068CBD0 and `ConversationData::s_classInfo` (0x00C01B78, between
  GameModeDialog's and GameModeCutscene's) merged in; `ConversationData.cpp` deleted.
- **GameModeController / GameModePregame / GameModeGUI**: the message `GetType` fragments in `src/Messaging/*MessageType.cpp`
  folded in by `tu_restore.py restore` (script). The script also moves a unit's `.text$yc` Map statics to
  `CCPlaceable.cpp` (the initializer region's tu_map object, 0x00ACE023..): those stay in their units, fixed by hand.

Kept apart on evidence: `GameModeFixed`/`FlyCam`/`Dead`/`Combat`/`CameraControllerExplore` (tu_map 0x0076D3C0 groups
them; GOG's `.CRT$XCU` has a separate k=4 block per mode), the four `src/Tools/GUI*` screens (each `s_classInfo` follows
its own class's COMDAT typeinfos in `.data`), `SaveLoadProxy` vs `LookAt` (tu_map 0x006C9E40).

Measured (`no_order_audit.py --strategies smart_non_stray`; the base link needs a measurement-only object defining
`list<void*>::_Incsize`/`insert`, which `STL_unit_01.cpp` declares `extern template` and nothing defines):

| scope (1,272 annotated main-.text fns) | before | after |
|---|---:|---:|
| in lockstep runs >= 2 / >= 4 | 948 / 643 | 958 / 651 |
| in order (LIS over GOG order) | 931 | 935 |
| in-file OOB, Cutscene + CutscenePlayer | 68 + 5 | 71 |

Global counts move by ICF representative choice (same link order, the kept copy of identical COMDATs changes when an
object's COMDAT set changes; e.g. `_Allocate<char>` leaves `DAThreadManager`): exact 23 -> 6 (19 of the 23 were
accidental), in_order 17,319 -> 17,321, runs>=16 4,166 -> 4,150; misplaced_rank 1,296 -> 1,571 is the rank renumbering after
removing the 0x00917480 stray object (rank 731 vs GOG 1251).

Open, for other scopes: `Cutscene.cpp` still defines seven `ECString` globals of AnimBase's object (`DAT_00C4C158..`,
"<chest>", "GlovesM1", ...; `.bss` next to `AnimBase::s_lastOpacity` 0x00C4C150): they belong in `src/Animation/AnimBase.cpp`
and are 7 of Cutscene's 9 ordinary initializers (GOG 3: the follower map, s_emptyKey, s_emptyParameter). `GameModeDead::vf78`
carries the annotation 0x00917480 (`Stub::ReturnOne_4`, a Scaleform fold survivor in `GFxMovieDefImpl`'s object). `AddInList.cpp`
(0x005EDB60) belongs to `AddInsManager.cpp`; `GameModeData.cpp` (0x005D4A50, 0x005D4AB0) to `CClientExoApp`'s object.
Template-static counts of package A (k*c zero slots) are not changed: which headers the original units included to
reach their `ECDynArray<Attribute<X>>::s_default` sets is not shown by anything but the count.

## 14. Progress: the `0x00401DB0..0x00401ED0` COMDATs belong to the `EclipseGame` object (w22, 2026-12-05)

`src/GUI/IGUISystem.cpp` was not an original unit: its `MakeIGUISystem` (`new IGUISystem()`, annotated as `~IGUISystem`)
existed only to emit the vftable, and pulled in the `Attribute<int>`/`Attribute<ECString>` vtables with all their
virtuals (`+1,376 B` at `0x00401E90`). Evidence that the six functions are COMDATs of the `EclipseGame` object:
`~IGUISystem` is inline (expanded in `GUISystem`'s destructor `0x00524880`; `0x00401E20` is called only by the GUI
constructors' unwind funclets `0x00A81A63..`), the deleting destructor is the IGUISystem/NullGUISystem vftable slot, and
`EclipseGame` constructs both (`IGUISystem::Clone` `0x00402B90`, `new NullGUISystem` at `0x0040647B`); LocString's
implicit assignment is emitted by the same unit. `StaticClassIdPtr` is inline but never expanded: `GetClassInfo` jumps
to it and `RegisterClass` `0x00402C10` keeps `ecx` across the call, which a same-unit non-inline body would not give
(tried: defining it in `EclipseGame_Main.cpp` loses `RegisterClass`). `UpdateSplashScreenTask::Execute` `0x00401ED0`
(the task `InitializeGraphics` starts at `0x0040E8CE`; its loop flag `g_splashScreenActive` is defined in the unit) is
the next function of the same object.

- `IGUISystem.h`: `StaticClassIdPtr` (`__declspec(noinline)`), `GetClassInfo` and `SceneIdByName` inline in the class;
  `StaticClassIdPtr` defined first (VC8 emits a class's inline members in definition order; defined last it lands
  just before the deleting destructor, out of class just after it).
- `EclipseGame_Main.cpp`: name-only annotations for `0x00401DB0..0x00401E90`, `UpdateSplashScreenTask::Execute` moved
  in; `IGUISystem.cpp` and `UpdateSplashScreenTask.cpp` (and their emit helpers) deleted.
- `tools/link/no_order_audit.py` now links the project PCH objects (`pch_manifest.json`), as `pure_link` does.

| Metric (smart_non_stray) | before | after |
|---|---:|---:|
| jump at `0x00401E90` | `+1,376 B` | gone (`0x00401DB0..0x00401ED0` move in lockstep at `+256..+288 B`) |
| shift at `0x00401F30` (`EclipseGame::Get`) | `+1,328 B` | `+256 B` |
| exact prefix (all / annotated) | 7 fns, 192 B / 4 | 10 fns, 384 B / 5 (`_Allocate<char>` now folds out of `DAThreadManager`, as in GOG: an ICF tie-break, not a source fix) |
| exact VAs / in_order / runs>=16 | 13 / 17,320 / 3,994 | 24 / 17,342 / 4,120 |

Measured on this branch's plain build, with a measurement-only object for `std::list<void *>::_Incsize`/`insert`
(appended last): no unit defines them on this base (`STL_unit_01.cpp` declares them `extern template`; `ClientAIMaster`,
which used to emit them, is `/Yu AIPCH` now), so both the audit link and `measure_link` (`name_splits` 5: the known 3 plus
these 2 undefined) miss them. Still open in the object: `LocString::operator=` lands after `EclipseGame::Get` (exe: before
`Execute`); the unit's `locale` COMDATs (`_Incref`, `_Decref`, `~locale`, `getloc`) and `~IAttribute` land ahead of
`StaticClassIdPtr` (`+384 B` at `0x00401D80`); `RequestExit` (`EclipseGame.cpp`), `DirectoryEntry::DirectoryEntry`,
`Task::RunInline`, `~LocString`, `~IObservable`, the Scaleform closures (`TaskRunInline.cpp`) and `~IAttribute`
(`Attribute.cpp`) at `0x00401BD0..0x00401DA0` look like the same object's leading COMDATs (the `-48 B` at `0x00401C50` is
`TaskRunInline.cpp` putting `~IObservable` and the Scaleform COMDATs ahead of `RunInline`).

## 15. Progress: GUI screens and their message classes, VC8 emission passes (w22, 2026-12-05)

Measured with `no_order_audit.py --strategies smart_non_stray` on this branch's base (1b2a5ec9b1) and after; the base
links only with an audit-only object for `std::list<void *>::_Incsize`/`insert` (no unit of that base emits them;
measure_link lists them as its 2 `undefined name` splits).

**How VC8 orders a unit's functions** (minimal units, `build/tu/exp`): `c2` compiles in passes over the unit's functions
in definition order; a function is compiled when every function of the unit it references (calls, inlined callees,
address-of, vftables it builds, EH funclets) is already compiled, else it waits for the next pass. Class-template
members and function templates (even trivially inlined ones, also explicit instantiations) are instantiated at the end
of the unit, and so are compiler-generated functions (implicit virtual destructors, `??__F` atexit helpers of
function-local statics), so any function using one is emitted in a later pass. A header PCH does not change this.
Inline COMDAT functions give their callers no register knowledge; non-inline functions earlier in the unit do (moving a
header-inline function into a unit as an ordinary definition changes its callers' registers: make it
`inline __declspec(noinline)`, as for `GUIScene::GetClassInfo(...)` 0x00619AF0). In `ScriptCommand.cpp` the late
passes come from `SmartData::Attribute<T>::Get`, `ECDynArray<T>` members and message destructors (header templates);
the exe has almost every handler in its first pass, so its headers did not give those members bodies the unit could
instantiate. Local fix done: `GetVariables<T>` as plain overloads (first pass 375 -> 391 of 539).

**Objects restored** (each a screen with its message classes' constructors, `Create` factories and virtuals, which
`tu_map` cut by key): GUILogin 0x006191A0..0x0061FBA0, GUIBookback, GUICommunityFeatures, GUIScreenshots,
GUIContentManager (0x007228A0..0x00724610), GUIPurchaseConfirm (0x00724610..0x00725B30), GUICrafting, the loading
screens 0x007280B0..0x00729030 (`src/GUI/GUILoading.cpp`), GUILevelUp 0x00733930..0x00734360, GUICharGen
0x00734360..0x0073BF30, DragonAgeGUISystem 0x006058C0..0x006169F0, RunClientScriptMessage, CCTrigger
0x00798DB0..0x0079B840 (Audio pieces into `src/World/CCTrigger.cpp`); ListQueue<ECString>::PopFront into
LoadGameMessage; ChunkPool<Command> members into ScriptCommand; ShowContainerGUIMessage's constructor (0x0064DC00) to
ScriptCommandCore. 102+ files deleted; measuring link identical (25,223 / 16 / 9, name_splits as base, no LNK4006).

| Metric (smart_non_stray) | base | after |
|---|---:|---:|
| in_order / runs | 17,347 / 11,086 | 17,569 / 11,171 |
| Game/World/GUI/Scripting in_order | 6,331 | 6,553 |
| runs>=16 | 4,182 | 4,097 (Scaleform/Renderer regions moved by COMDAT winners; not these files) |
| misplaced_rank objs | 1,426 | 1,236 |
| in-file OOB | 5,177 | 5,253 (merged units emit their message virtuals in later passes) |

**Next:** `ScriptCommandCore.cpp` + `ScriptCommand.cpp` are one object (0x0064DC00..0x00679670): `InitializeCommands`
registers both halves' handlers, and the merged unit has GOG's `.CRT$XCU` fingerprint (4 ordinary initializers, 11
template statics: Core's 7 are a subset of ScriptCommand's 11; GOG 4 live + 44 zero slots). The scripted merge fails to
compile (two `operator new` placement forms, `FirstObjectId`, `ScopedVisualEffectParams` defined differently).
The GUI messages' `GetName` functions (local static ECString, `??__F` helper) land one pass after GetType/Clone/InitType.

## 16. Progress: Scaleform, Fesl and DirtySDK units (w22, 2026-12-05)

Measured with `no_order_audit.py --objs build/link/plain --strategies smart_non_stray` on this branch's base
(`1b2a5ec9b1`) and after. The base link fails without help: `ClientAIMaster.cpp` no longer instantiates
`std::list<void *>::_Incsize`/`insert` that `STL_unit_01.cpp` calls (also the two new `name_splits` rows, 0x00649AD0 and
0x007D4F60); both audits were run with a measurement-only object holding `template class std::list<void *>`
appended at the end of the link (not committed). Per-band swing: `Σ|step|` of the shift between consecutive
annotated functions placed in the band, and the longest in-order chain (LIS).

- **The text field object (0x0091F890..0x0092F920) is one unit again**, `GFxEditTextCharacter.cpp`: 301 functions
  from 33 files (`GFxTextField`, `GASTextFieldProto`, `GASTextFieldObject`, `GFxEditTextCharacterDef`, the clipboard,
  key map, image desc, range and the `*TextComdats` holding files), in exe order, with the ActionScript function
  tables. The rdata order gives the boundaries: the load-states object's data ends at 0x00B49288, the text field's
  starts at 0x00B49510; its first COMDATs (`gfc_stricmp`, `GASString::~GASString`, ...) are the header-inline code
  it is first to use. 64 of the unit's 66 emitter helpers went: its own code emits those COMDATs by natural use.
  Merging needs care: `tu_restore`'s merge keeps each directive once, so a `#pragma inline_depth()` reset after a
  second region is lost (every later function compiled at depth 0: 66 differ); `dao_vc8_intrin.h` from
  `GFxTextFormat.cpp` came along unused. `GFx_StringToIMEStyleCategory` and its two callers stay in
  `GFxTextField.cpp`: in the merged unit VC8 stops passing the helper's argument in `ebx` (not intrin.h, not the
  pragmas, not the callers' distance; the preamble alone is innocent). Swing in the object: 168 steps /
  3.23 MB / LIS 126 of 326 -> 153 / 1.99 MB / LIS 194 of 334. What remains is VC8's emission order of the
  inline COMDATs (each comes out where the unit first needs it).
- **Template holding files dissolved.** `GASPrototype.cpp` is gone (42 instantiations) and
  `GHashTemplateInstantiations.cpp` keeps 8 of 34: each is a name-only annotation in the unit of the object the exe
  places it in, which instantiates it by natural use (the proto classes, `GFxMovieRoot`, the font units, the AS
  character, the environment). The 8 left (`0x00919500`, `0x00933AC0`, `0x00936560`, `0x00936610`, `0x00936910`,
  `0x009372E0`, `0x009388A0`, `0x00961140`) are emitted by none of the candidate owners as they are written now.
- **Emitter helpers** (unannotated `Emit*`/`ForceEmit*`/`Construct*` functions nothing calls): 77 removed from 43
  Scaleform and Fesl files, each file compiled without them and a helper kept only when a function it targets then
  stopped matching. About 25 files keep theirs (their target is not emitted by any real code of the unit as written:
  Fesl `ConnectionManagerImpl`, `TxnPacket`, `IntrusiveList`, the achievement copy constructors; GFx `GAtomic`,
  `GUnopenedFile`, `GPtr`, `GRenderer`, the movie-clip object destructor, ...); the rule: delete, check,
  restore what loses a function.
- **DirtySDK data:** the TagField tables, the base64 and days tables are defined by their users in exe order
  (`ExeConstants.cpp` gone); `Xml.cpp` has the exe's unreferenced high-nibble table before `_Xml_Hex`.
- **The early band's small net shift is cancellation, not order.** Base: entry `-3,008 B` at 0x00416D60, exit
  `-2,160 B`; our span is 864 B longer. Our band objects hold 5,504 B of code no annotation names (55 deleting
  destructors 2,336 B, 9 adjustor thunks, 4 template COMDATs, 76 others) against the exe's 72 unannotated functions
  (2,008 B); 16 annotated stubs (368 B) are kept by ICF in other bands, 288 B come in. Inside, the Fesl part
  (0x0041CAD0..0x00443FC0) is scrambled: 634 shift steps, Σ|step| 8.2 MB, LIS 537 of 1,148, because its files are one
  per class while the library's objects interleave classes (rdata order shows the object sequence; shared literals
  make strict blocks impossible, so the boundaries still need judgment). The kernel part (0x00416D60..0x0041CAD0)
  is 54 steps, and DirtySDK (0x00443FC0..0x00451780) only 5: one function, `ProtoUpnpParseSsdpResponse`
  0x0044A500, comes out of VC8 after `ProtoUpnpControl` instead of in source position (static or not).

| Metric (smart_non_stray) | base | after |
|---|---:|---:|
| global annotated in order / runs>=16 | 17,333 / 4,094 | 17,455 / 4,140 |
| Scaleform + libjpeg: in order / runs>=16 / comb runs>=16 / net | 3,026 / 567 / 634 / -5,709 B | 3,144 / 609 / 699 / -5,773 B |
| Scaleform band swing (steps / Σ|step| / LIS) | 2,093 / 59.1 MB / 3,026 | 2,017 / 53.1 MB / 3,144 |
| Early band: in order / runs>=16 / net | 1,014 / 457 / +608 B | 1,013 / 435 / +848 B |

Left: the Fesl objects (choose boundaries from the rdata order, then merge per object as above); the other
Scaleform objects split by class (`GFxMovieRoot` with the mouse state, place-object and load-queue files; `GFxAction`
with its `*TextComdats` and environment files; the sprite object); the 8 hash instantiations; the remaining emitters.
Data still open in these libraries: DirtyNetWin's 2,596 B `.bss` block after `g_socketState` (no code reads it),
the Fesl legacy-command `.data` tables (shorter than the exe's), the 553 B line-break class table at 0x00C1735A
(no reader in the exe), `ExeConstants.cpp` in Scaleform (scalars the users load from memory).

The early band's runs>=16 dropped (457 -> 435) with no source change in its order: ICF keeper reshuffles from the
removed helpers move a few stubs (the band was already scrambled, see above). Measuring link: 25,223 identical /
16 equivalent / 9 differs (the base's 9 x87 functions); name_splits 5: the base's 3 plus `std::list<void *>::insert`
(0x00649AD0) and `_Incsize` (0x007D4F60), undefined since `ClientAIMaster.cpp` stopped instantiating them (not this
change).

## 17. Progress: Animation / Physics / Resources units (w22-tu-anim, 2026-12-05)

Measured with `no_order_audit.py --strategies smart_non_stray`, both links on one library placement (the lib
placement moves between runs when `pure-exe/libobjs` is re-placed; pin it with `--libobjs`) and the pre-AIPCH
`ClientAIMaster.cpp` object (HEAD fails LNK2019 on `list<void*>`). ICF survivors move with the object list
(`_Allocate<DisplayModeEntry>` jumped from 0x00401120 to 0x00691720 when four Physics objects went away), so the global
counts carry noise; the local lockstep count is the cleaner signal.

| | before | after |
|---|---:|---:|
| exact / in_order / runs / runs>=16 / comb runs>=16 | 12 / 17,315 / 11,108 / 4,049 / 5,516 | 34 / 17,329 / 11,105 / 4,082 / 5,607 |
| lockstep pairs: PhysicsScene 0x00820E20..0x0082FF70 | 63 / 162 | 70 / 162 |
| lockstep pairs: LookAt 0x006C9E40.., PartLookAtController..MapLocation 0x007F53C0.. | 14, 18 | 15, 20 |

- LookAt's part settings (0x007F5C40..0x007F6370) are their own object (`PartConfig.cpp`): own `.bss` block before
  MapLocation's, own `.CRT$XCU` block. Both units have 6 template statics in GOG (1 live + 6 zeros each); ours 2 and 0:
  `LookAt.h`'s include closure is short of the original's (header work).
- PhysicsScene's object absorbs UserDataEncoder, RaycastReportRay, PhysicsActorPairFiltering and Physics_Funcs (their
  functions interleave). VariableSetPool's members stay apart: with their bodies in the unit (explicit or implicit
  instantiation) five SetActor*/SetCloth* callers lose 4 bytes of frame; likewise the `hash_map::operator[]`
  instantiation (CreateMaterial +8 bytes).
- SpellRimSlots + KeyedEntryList + RimRefCount are one object (one `.CRT$XCU` block with `g_rimRefCounts`,
  `KeyedEntryList::s_entries`, `FormPackage::s_slots`); FormPackage.cpp (Game) belongs to it too.
- Emitters replaced by natural definers: 0x00827140 (`_Hash::insert` of PhysicsScene's material table), 0x00830ED0,
  0x00820EA0, 0x00820F10, 0x00819920; verification factories and `g_triggerReportForVtable` removed.

## 18. Progress: Rendering/Video units, and what VC8's emission order depends on (w22-tu-render, 2026-12-05)

**Units restored.** `Object` (0x00542610..0x0054FEE0) took its four Rendering fragments (`RemoteMaterial`,
`NodeAttachDependency`, `TriggerSubObject`, `ObjectFacialAnim`: 7 functions at their exe places, 228/228 bar the known
x87 `GetSnapToPointPosition`); the vector `_Tidy` fold at 0x0046C760 is annotated in `SubmissionQueueProgram.cpp`, whose
object it sits in, as the instance that unit emits (`std::vector<void *>::_Tidy`). `EclipseUmbraCommander`
(0x0045AFE0..0x0045D080, proven by the World pass) took ValueRef.cpp's 0x0045AFE0..0x0045C190 and the object's `.bss`
block 0x00C1EBF0..0x00C1EC00 with `g_viewState`'s initializer/atexit pair. `tools/tu_restore.py restore --check
--revert-on-fail` (with `TU_ONLY_DIRS=Rendering,Video`) ran over the scope's 41 remaining objects: `BinkVideo`,
`MaterialObject`, `D3DPixelShader` put in exe order and `MaterialState`'s leading high-confidence object
0x004F85D0..0x004F93A0 (`Graphics::Provide*Parameter`) split into its own unit; the rest were in order or refused
(medium-confidence single-function files, functions bound for `src/Core`, annotations inside definitions in
`SpeedTreeLibrary.cpp`/`ObjectNodeEmitterSpriteLinked.cpp`, `MaterialParameterNames` 0x00506870 and `LodManager`
losing matches). Folds annotated where their object emits them: 0x00597CF0 `NxTriangleMeshShapeDesc::isValid` in
`XMLToGff4Converter.cpp` (its `Emit_` helper deleted), 0x008676D0 in `D3DGraphicsDriverManager.cpp` as its
`ECDynArray<DisplayModeEntry>(unsigned)` (same bytes). `Object.cpp`'s `ObjectAttachDependency` vftable helper is gone
(the constructor emits the vftable and deleting destructor).

**Still separate, by cause.**
- `ObjectNodeLookup.cpp` (`BindEmittersToFollowedActorShapes` 0x00548A70, `BindEmittersToPhysics` 0x0054DD80, both
  `Object`'s): the mechanism is in place (dev/compiler_tips.md, "One unit, two inlining choices"): `ECDynArray::Begin`
  and `End` are plain `inline` (whole reach checked; `ApplyBlendGads` 0x007D8240 rewritten to match), and the file
  needs no `Begin`/`End` instantiations any more. The move itself waits on one name: in `Object.cpp` the exe's call
  to 0x0053F290 must be `*dependencies.At(0)` (a `noinline` `operator[]<Dependency*>` there would take the unit's
  other `dependencies[i]` out of line), and the address library names 0x0053F290 `operator[]`; `At` and `operator[]`
  compile to identical bytes, so that name is not proven either way (scratch/tu9/addrlib_batch19.md). Prepared and
  checked: `Object.cpp` with both functions at their exe positions (`*object->dependencies.At(0)`, the
  `GetDependency` helper for the loop's element, `emitters.IsEmpty()`) is 276/277 MATCH, 0x00548A70 0 bytes differ with one
  reference name (At at operator[]'s address).
- `~XMLToGff4Converter` 0x0057A550 sits in `ConstructMorphMergeObjectTask`'s object (its only caller is
  `LoadObjectBlueprint` 0x0057A6F0 there): defined in that unit it inlines its member vectors' destructors and calls
  `~ECString` where the exe calls `vector<void*>::_Tidy` and `~wstring`, so it compiles right only with
  `XMLToGff4Converter.cpp`'s declarations. Probably an implicit (header) destructor in the original.
- `SpeedTreeForest`: `SpeedTreeInstanceLod.cpp`/`SpeedTreeLibrary.cpp` are interleaved with it, but
  `SpeedTreeLibrary.cpp` has an annotation inside a definition (line 43) and several fragments are kept apart on purpose
  (`SEPARATE_FILES`, EH nothrow inference).
- `D3DDriver_Funcs.cpp` + `D3DTextureVolume.cpp` (0x00874A60): merged, 0x00875690 stops matching.
- `MaterialPassTemp::GetState` 0x0054F890 (`MaterialBuilderXML2.cpp`) is an ICF survivor in `Object`'s range: the
  `Object` getter it folds with is not identified.
- Not `RenderContext`: 0x004662A0 (`NullCommander::~NullCommander`, the local class of
  `EclipseUmbraScene::BuildSceneDatabase`) and 0x004662D0 (`Matrix4x4f::Inverse`, only caller 0x00466CDC in
  `EclipseUmbraScene`) open the `EclipseUmbraScene` object; `tu_map` cut it at 0x00466820. `Inverse` belongs in
  `EclipseUmbraScene.cpp`, not `RenderContext.cpp`.

**VC8's function emission order (measured with `cl` 14.00.50727.762, /O2 /Ob1 /Gy).** The order of `.text`
COMDATs in an object is not source order. One pass over the functions in source order compiles a function only when
everything it references in the unit is already compiled; the others wait. Templates (class template members,
function templates, and member functions of local classes) are never ready in that pass: their bodies are
instantiated after it, and every function that calls or inlines one waits for them. Then waves: the pending
instantiations first, then the waiting functions in source order, each compiled when its in-unit references are
(callers of a waiting function wait in turn). Explicit instantiation, a PCH, `#pragma` switches, namespaces, `/Z7`,
`/Ob0`..`/Ob2` and unit size change none of this. So within an object the exe's order is `pass 1` then the waves,
each in source order, and a function the exe has among pass-1 functions cannot have used a template in the original.
Example: `CCArea::ReadStoreList` 0x0067AC00 is in pass 1 in the exe but waits in ours, because our body declares
local structs with constructors (local-class members are template-like). The `vc8_wave` counts in §4/§6 measure these
source-shape differences, not definition order: they shrink by rewriting such functions, not by moving them.

**Measured** (`no_order_audit.py --strategies smart_non_stray`; the base link has two unresolved `std::list<void*>`
members referenced by `STL_unit_01.cpp`, so these runs add `/FORCE:UNRESOLVED`):

| smart_non_stray | base (1b2a5ec9b1) | after this pass |
|---|---:|---:|
| exact VAs / in_order | 14 / 17,326 | 12 / 17,322 |
| runs>=16 (annotated / combined) | 4,169 / 5,680 | 4,006 / 5,399 |
| misplaced_rank objs / stray objs | 1,534 / 173 | 1,366 / 171 |
| src_oob / icf-comdat | 147 / 605 | 143 / 607 |
| leading COMDATs | 163 / 14,976 B | 146 / 12,352 B |

The run losses come from link.exe's ICF survivor choices, which move with any change to the object set (the first
object's `_Allocate<char>`, `std::bad_alloc` and string COMDATs already change place when the four small `Object`
fragments disappear); the same build with only the 0x0046C760 annotation moved back gives 10 / 17,311 / 4,092.
Measuring link before and after: 25,223 identical, 16 equivalent, 9 differs (the known x87 functions), name_splits 5
(the base's).

## 19. Progress: Core / Data / App units and emit helpers (w23, 2026-12-05)

Script restores: `tu_restore.py plan --all` has one in-scope object it can merge (`Console` 0x00840B00, `Console.cpp` +
`ConsoleString.cpp`); rejected: `ConsoleString.cpp` was split out of `Console.cpp` by `e9ec27d3b1` to fix the data
order (`data_compare`), so tu_map's grouping is the wrong one there. Every other multi-file object with Core/Data/App
files moves functions into or out of other folders' files (listed below).

Moved by hand (each file daochecked, every function still matches):

- `CClientExoApp::StaticClassInfo` 0x005D4A50 and `~GameModeData` 0x005D4AB0 (`src/GameModes/GameModeData.cpp`, deleted)
  into `CClientExoApp.cpp`. StaticClassInfo must stay `inline __declspec(noinline)`: a plain same-unit body drops
  `RegisterClass`'s `mov ecx, esi` (as for `IGUISystem::StaticClassIdPtr`, §14). `~GameModeData` is emitted by the unit
  that defines GameModeData's out-of-line virtuals (`FreeContents`, `vf18`); `CreateGameModeDataForVtable` is gone.
  In the exe its only references are `GameModeLoadingData`'s unwind funclets (0x00AA3840..).
- `swprintf` 0x004C0330 (the counted inline of `<swprintf.inl>`, static in every unit; other units' copies fold into it)
  and `WideEqualNoCase` 0x004C0350 (only callers: ECString's no-case compares) lead the ECString object, not
  EngineServices' (`LaunchProcess` 0x004C0260 is EngineServices' last function): moved into `ECString.cpp`, the
  `dao_emit_swprintf_counted` wrapper is gone.
- `ECDynArray<pair<int,int>>::IndexOf` 0x005DF7E0 and `vector<ECDynArray<ECString>>::resize` 0x005E7D80: their callers
  (`BuildResolutionChoices`, the constructor 0x005E7DD0) are in `CClientOptions.cpp`, which already emitted both. The
  annotations moved there; the copy in `App/FreeFunctions.cpp` (+ `EmitAppFreeFunctionsIndexOf`) and
  `CClientOptionsCtor.cpp` are gone.
- `ECMemory::AllocateInPool` 0x00413700 now uses the real `PoolScope` (the local `PoolIdGuard` class was a copy): its
  unwind funclet 0x00A701D0 is what makes the object emit `~PoolScope` 0x004136F0, so `dao_emit_PoolScope_dtor` is gone.
- Helpers that emitted nothing the unit is annotated for, dropped: `dao_emit_RegisterToken` (TokenManager; RegisterToken
  is ValueRef's), `g_vector3MagnitudeEntry` (Vector3.cpp), `g_emit_Vector4f_Distance`, `g_emit_AABB_assign`,
  `g_emit_CollisionObject_assign` (targets annotated in Vector3f.cpp / ShadowMaps.cpp), and AttributeLinkDefs' copy of
  `Attribute<ECHashMap, NamedMemberLookup>::GetValueAddress` (TokenManager.cpp emits it from its own calls).

Where the remaining Core/Data/App emit helpers' code really comes from (the real user is in another folder or an owned
template file; a funclet parent is found through the unwind map -> FuncInfo -> handler stub -> `push` in the prologue):

| helper (file) | exe function | its object / real user |
|---|---|---|
| `g_matrix4x4fCopyAssignmentEntry`, `ConstructAABB` (AABB_Matrix4x4f), `DestroyCollisionObject`, `dao_emit_Plane_dtor` (CollisionObject), `dao_emit_Vector3f_default`, `g_vector3MagnitudeEntry`, `g_vector4fDistanceEntry` (Vector3f) | 0x00451950..0x00451CD0 | ShadowMaps' object (0x00451790..0x004523B0+): the COMDATs sit between `ShadowMaps::ReleaseCommander` and `Partition::Reset`; `~CollisionObject`/`~Plane` are called from `Partition`'s ctor/dtor funclets. The three Core files are fragments of `src/Rendering/ShadowMaps.cpp`, which already defines most of them |
| Sphere ctor/`Set`/`operator=` (Sphere.cpp) | 0x004D4F40.. | out-of-line functions of the Sphere object (21 callers call them): plain definitions once `SpeedTreeForest.cpp`'s unannotated inline copies are gone (a plain definition next to them is LNK2005) |
| `g_emit_ECString_At` (Core.cpp) | 0x004560F0 | FrameBufferEffects' object |
| `g_emit_ECStringPair_At` (CoreStringPairArray) | 0x005B7170 | SoundManager's object |
| `dao_emit_DeletingMap_SceneMap_DeleteAll` | 0x0062B530 | CreatureAbilities/CCParty object (`AbilityChains::Clear`) |
| ECListTraversal: `dao_emit_DirectoryEntry_GetNext`, GetPrev, GetNext_0xC | 0x00406030, 0x006AD400, 0x0071C190 | EclipseGame (`FindLanguageEntry`), CCCreature, CCCreatureStats objects |
| `g_emit_ArrayVector3_Index` / `g_emit_ArrayPointUA4f_PushBack` | 0x0053DD20 / 0x00A5A0B0 | ObjectNodeEmitter (`SpawnSplat`) / CDataArrays (`ReadFromSave`; the whole of `GraphicsVectorArray.cpp` is that object's) |
| `g_emit_UIntPtrMap_FindValue` (Map.cpp) | 0x0051F4F0 | GuiFSCommand's object |
| `dao_emit_INetLayer_dtor` (NameRegistry) | 0x00A32B20 | `CNetLayer` ctor/dtor funclets (0x00ACAED0, 0x00ACAF60) |
| StringMap / StringMap_B / StringMapMorphParameters / WStringMap specs | 0x005CB3F0.., 0x0056DE00.., 0x0084A7D0, 0x004601F0, 0x004F6EB0 | GdaTables, Morph, TexturePool, FrameBufferEffect, MaterialSemantic objects |
| `EmitAttributeFloatGetText` | 0x005E6110 | CClientOptions (its `Attribute<float>` ctor emits the vftable): GetText alone in CClientOptions.cpp differs by 2 swapped movs; needs SetFromText/GetTextInto 0x005E60A0/0x005E60E0 (Attribute.cpp) with it and Attribute.h's body-less specialisations gone |
| `g_emit_IntegerToECString` (TokenManager) | 0x005C7350 | its user in the object is `Attribute<AbilityInstance*>::GetTextInto` 0x005C7450 (Data/TemplateInstantiations.cpp) |
| `g_emitAttrUIntArrayGetValueAddressForChange` | 0x00403C70 | EclipseGame object |
| `EmitFreeFunctionAttrGetTexts` (Data/FreeFunctions) | 0x004A1CA0, 0x004B1BF0, 0x00613AB0 | OfferManager, ContentManager, DragonAgeGUISystem objects |
| `EmitAttributeUCharGetText` (SmartData_Funcs) | 0x0073B270 | GUICharGen's object (with `ConvertBoolFromString`/`ToString` 0x0073AFA0/0x0073B050) |

Measured (`no_order_audit.py --strategies smart_non_stray`, libobjs of `claude/w21-noorder-libs`; the base
`43b51eae5a` link has LNK2005s between `World/CCAreaPathing.cpp` and `Game/CCObjectPath.cpp`/`Game/FreeFunctions.cpp`
and an unresolved `CreaturePoolRef::Ensure` from the World merge, so both links ran with `/FORCE` added to a local copy
of the tool): exact 60 -> 22 (56 / 18 accidental crossings), in_order 17,356 -> 17,354, runs>=16 4,186 -> 4,214,
combined runs>=16 5,607 -> 5,680, prefix unchanged (7 fns / 192 B). measure_link: 25,234 identical, 17 equivalent,
0 differ; name_splits 1 (baseline 1); its 4 LNK4006 are the base's CCAreaPathing duplicates. The moved functions'
shifts follow the upstream drift; `~PoolScope`'s kept ICF copy moved out of IPlatform's object (identical forceinline
copies in other units: a link-wide tie-break).

## 20. Progress: emission-order model and `tools/emit_order.py` (w22, 2026-12-05)

The VC8 c1/c2 emission order inside an object is now a tested model (`dev/compiler_tips.md`, "Function emission
order inside an object"): c2 makes passes over c1's list and emits a function once everything it references
*before inlining* is emitted (cycle-closing references, the back edges of a reverse-list DFS, are ignored); c1 lists
functions at their definitions, implicit special members right after their first user, template instances and
**functions from the precompiled part of the unit** at the end, and inline virtual bodies right after the first
emitted user of their vftable. Template-looking COMDATs between ordinary functions in the exe are pass tails: the
functions after them waited for them (often through a call that was inlined, so nothing in their bytes shows it).

`python tools/emit_order.py <unit>` compiles the unit three ways (its flags; `/Od /Ob0` for the pre-inlining
references and c1's order of generated functions and instances; `cl /E` for translation-unit positions), prints our
order, the model's and the exe's addresses, and evaluates candidate edits (PCH boundary, defining a callee earlier,
an instance as an ordinary function) alone and greedily combined. `--validate [--sample N]` checks the model against
real objects: on 70 random units (seed 7) **90.7% of annotated functions** (1,064) are placed as predicted and 47 of 70
units are exact on them; over all 13,502 functions (STL instances included) 68.2%. Mispredictions are almost all in
the order of the instance/precompiled tail and in members generated by unreferenced header inline bodies.
`no_order_audit.py` now writes each object's in-file counts to `report.json` (`per_object`).

Applied to `src/Core`/`src/Data` (non-holding units with in-file OOB): the precompiled header is the only lever the
model finds that changes no bytes. Without it (`ECString.cpp`, `TokenManager.cpp`, all functions still MATCH)
in-file OOB goes 15 -> 13 and 24 -> 23 (`smart_non_stray`); in the object alone 16 -> 14 and 27 -> 26. Dropping
the PCH changes nothing in the other 36 such units. What blocks the rest:
- `ECMemory.cpp` (4): the exe emits `BlockPool::~BlockPool` (implicit) first, so something listed before
  `GetCurrentPoolId` generated it (a header inline body or a dead function `/OPT:REF` removed); ours is generated by
  `MemoryManager::MemoryManager`, which therefore waits a pass, and `EnsureInitialized`, `Free`, `Allocate`,
  `Reallocate` behind it.
- `TokenManager.cpp`: the exe's object alternates one or two ordinary functions with an instance tail
  (`FindRoot | size, _Allocate | operator= | _Construct, _Copy_backward | GetObject | Attribute<SmartObject *> ...`),
  i.e. nearly every function waited one more pass than the one before it; ours runs most of them in pass 1. The
  original's helpers were instances where ours are inline functions at their definitions (or not called at all).
- `Map.cpp`, `SynchSafePointer*.cpp`, `ArrayMemberIteratorImpl.cpp`, `PointerArrayMemberIteratorImpl.cpp`,
  `SmartDataConversions.cpp`, `StringMap_B.cpp`: instances spread over several exe objects (holding files).
- The audit's per-object in-file OOB of ~200 unrelated objects moved by +-1 between the two links (two objects
  changed, so ICF survivors and COMDAT owners shift; the global sum stayed 5,197): compare one object's own order
  with `emit_order.py`, not the global sum.

## 21. Progress: Animation / Physics / Resources, second pass (w23-tu-anim2, 2026-12-05)

Measured with `no_order_audit.py --strategies smart_non_stray`, both links with the same `--libobjs` copy
(`build/pinned/libobjs`) and the same tu map; measuring link before and after: 25,236 identical / 17
equivalent / 0 differs, name_splits 2 (both pre-existing: Fesl 0x004409A0, `ECDynArray<Waypoint>::s_default`).

| smart_non_stray | before | after |
|---|---:|---:|
| exact / in_order / runs / runs>=16 / comb runs>=16 | 9 / 17,744 / 11,043 / 4,316 / 5,662 | 54 / 17,771 / 11,027 / 4,254 / 5,679 |
| Anim/Physics/D3D/Input: in_order / runs>=16 / comb runs>=16 / net shift | 1,147 / 141 / 193 / -12,880 B | 1,162 / 156 / 217 / -8,608 B |
| Renderer/Online/Resources/GUI-Engine: runs>=16 / net shift | 651 / +6,592 B | 713 / +992 B |

The Game and Scaleform bands lose runs>=16 (1,840 -> 1,777, 605 -> 516) with no source change there: ICF
keepers move with the object list (50 of the 54 exact VAs are accidental).

- **PhysicsScene holds VariableSetPool and the material table's `hash_map::operator[]`.** With the pool's
  bodies in the unit the five SetActor*/MoveActorGlobalPose/SetClothParameter callers match in their plain
  shape: `Release(&set)` on the set itself and `variableSets.push_back(set)`; the `tmp`/`queued` copies were
  what the separate-unit build needed. CreateMaterial matches with the natural `operator[]` instance when
  it keeps `NxMaterialIndex nxIndex = material->getMaterialIndex(); unsigned int index = nxIndex;` (the
  exe's double `movzx`); the body-less specialization and its `param` reuse are gone. Both are VC8 treating
  an implicitly-inline template member (even uninlined) differently from an external function in the
  caller's register/frame allocation, not decl-count. The address library calls the pool `ChunkPool<T>`
  (`include/ChunkPool.h`, same layout); folding `VariableSetPool.h` into it is header work.
- **AnimBase / AnimationManager** restored by `tu_restore` (in-file order only); pragma pairs balanced.
- **Emitters.** `~TriggerEventObj` 0x00838DD0 is inline in its header (only onTrigger's unwind funclets call
  it); `~PartLookAtController` 0x0069FC90 is emitted by CCCreature's unit (vftable); `~PNGFileAccess`
  0x00720750/0x00720760 are GUIScreenshots' leading COMDATs (inline dtor once in `PNGFileAccess.h`, six
  private copies removed); `swprintf` 0x004BF090 is the CRT inline, first used by ECLog right before
  `ECLog::ECLog` (tu_map's Resource cut is one function late); `DirectoryEntry::DirectoryEntry` 0x00401C50 is
  EclipseGame_Main's COMDAT (a plain definition collides, LNK2005, with every unit's inline copy; the
  measuring link's `/FORCE:MULTIPLE` hides this, the audit link shows it). Block, BlockRef, File,
  ModuleResourceManagerCtor emitters and seven dangling emitter declarations were not needed.
  Kept: `NxEffectorDesc` 0x00837750/0x00837760 -- their only users are NxuStream2's (funclet of 0x008C2C78,
  vftable ref at 0x008C5D97), but the exe keeps the PhysX-conversions object's copies, so a function the
  link removed built an `NxSpringAndDamperEffectorDesc` there; the stand-in moved into
  `PhysicsNxConversions.cpp` at that position. Not done: `PhysX_unit_01.cpp`'s `NxTriangleMeshShapeDesc`.
- **STL holding units.** ErfSource's `ECHashMap::Previous`/`erase` (0x004D0AD0/0x004D0B30) are instantiated by
  ErfSource itself (name-only there). Left: `ECList<DirectoryEntry>::front` 0x005D7080 (CClientExoApp's
  object), `ECList<void*>::erase` 0x0062ABC0 and `pair<list<void*>::iterator,bool>` (CreatureAbilities'
  object), `list<void*>::push_back` (still needed; AnimationManager's restore did not change its emission).
- **RigidBodyPrototype object** is 0x0081B930..0x0081CCE0: its deleting destructor 0x0081C450 follows
  SplitByShape, and the unit with the constructor (vftable) emits it; merged into `PhysicsUserRecord.cpp`
  (`#define WIN32` now first, so the NX_CALL_CONV check passes).
- **CNetLayer** (tu_map 0x00A40740..0x00A454D0) is four objects, not one: the files are contiguous blocks
  with no interleaving (Internal 0x00A40740, Window 0x00A417C0, BufferPool 0x00A42E70, InternalWin32
  0x00A43760) and CNetLayerWindow alone needs `/EHs`.

## 22. Progress: EclipseGame tail and holding-file members emitted by their objects (w22, 2026-12-05)

- **EclipseGame object.** `ECHashMap::Insert` 0x00413100 and the member table attribute's out-of-line members
  (`AddMember`..`RemoveMember` 0x00413370..0x00413630, `CreateMemberIterator` 0x00407290, `FindMember`/`GetMemberName`
  0x00408240/0x00408260, `NamedMemberLookup::FindMember`/`GetMemberName` 0x004072F0/0x00407350) and
  `Attribute<int>::SetFromText`/`GetTextInto` are defined in `EclipseGame_Main.cpp` in exe order (the object emits
  `NullGUISystem`'s and `Attribute<int>`'s vftables, which reference them; `IGUISystem`'s vftable is emitted earlier
  but the exe has none of them there, so the original's earlier unit did not see their bodies). `MapMemberIteratorImpl`'s
  members are out-of-line template bodies in their header; `_Hash::_Copy`, the table's `GetText`/`GetMemberId`/
  `HasMember` and the `Attribute<ECString>`/`<int>` members carry name-only annotations on the unit's natural instances.
- **Holding files, by script.** For every annotated function of a holding file (`Attribute.cpp`, `ECDynArray*.cpp`,
  `Data/Core TemplateInstantiations.cpp`, `MessageFactoryRegistry.cpp`, ...) inside a `tu_map` object owned by an
  engine file, a name-only annotation was tried in the owner and daochecked: about 215 of 367 compile in the owner from
  its own use with the exe's bytes. Their specializations, explicit instantiations and forced-emission blocks left
  the holding files (`MapMemberIteratorImpl.cpp`, `ECDynArray_Pathfinding.cpp`, `ECDynArray_RimTree.cpp`,
  `Scripting/ECDynArray.cpp` emptied and deleted). Kept: instances whose owner emits another template argument of a
  folded body that other units call by its own name (`StringMap<VectorUA4f>::Find` 0x004C5BF0, `FindMember<void*>`
  0x005D8530 body). In the pure link 47 of the moved functions now sit in their GOG object (138 already did; 39
  are still won by an earlier non-owner that also uses them, e.g. `ECDynArray<int>::At` in `ObjectNodeLight`).
- **Pure link fix.** `STL_unit_01`'s `extern template` left `list<void*>::_Incsize`/`insert` undefined (LNK1120 on the
  base); addr-parity's merge settled it with the `push_back` instantiation.

| Metric (smart_non_stray; base `1b2a5ec9b1` + that link fix) | before | after (`888331c06c`) |
|---|---:|---:|
| exact VAs / in_order / runs>=16 | 10 / 17,322 / 4,161 | 22 / 17,397 / 3,988 |
| misplaced_rank objs | 1,489 | 1,559 |
| top-30 shift-jump sum \|delta\| | 581,440 B | 570,544 B |
| Attribute.cpp lump jump | +31,184 B (0x006C21C0) | +17,200 B (0x006F87A0) |
| Main/Core/App net shift | -4,064 B | -192 B |
| leading COMDATs | 166 / 15,696 B | 153 / 13,168 B |

runs>=16 and misplaced_rank got worse through link order alone: the holding objects' `smart_non_stray` keys moved
(`Data/TemplateInstantiations.cpp` rank 748 -> 834, `Attribute.cpp` 768 -> 781) and their remaining lumps now split
runs elsewhere. After merging addr-parity (`43b51eae5a`) and splitting `Core/Math.cpp` into its six objects: exact
14, in_order 17,422, runs>=16 4,295, misplaced_rank 1,449; measuring link 25,235 identical / 17 equivalent / 0 differ,
name_splits 0, no duplicates.

Next: the 39 still-misplaced moved functions (the early non-owner's use is the source shape to check); the EclipseGame
object's leading COMDATs 0x00401BD0..0x00401DB0 (`RequestExit`, `DirectoryEntry`, `TaskRunInline.cpp`'s cluster,
`~IAttribute` still annotated in `Attribute.cpp`); `Attribute.cpp`'s remaining 331 functions sit mostly in Game/GUI
objects.

Follow-ups after merging addr-parity `1912ca6f90`: `Attribute<AbilityInstance*>::GetTextInto` 0x005C7450 moved into
`TokenManager.cpp` (it is `IntegerToECString`'s user there; the forced-emission pointer is gone) and
`ECList<DirectoryEntry>::GetNext` 0x00406030 into `EclipseGame_Main.cpp` (called by `FindLanguageEntry`). Not done:
`Attribute<float>::GetText` 0x005E6110 in `CClientOptions.cpp` still differs by two swapped `mov`s, as the
specialization or the natural instance, with or without `Attribute.h`'s body-less declaration (its `SetFromText`/
`GetTextInto` 0x005E60A0/0x005E60E0 are already emitted there); 0x00403C70 is a folded `GetValueAddress` that
`AttributeLinkDefs.cpp` and `TokenManager.cpp` define under other template arguments and `EclipseGame_Main.cpp` only
calls. Branch state then: exact 150 (146 accidental), in_order 17,805, runs>=16 4,351, misplaced_rank 1,408; measuring
link 25,236 identical / 17 equivalent / 0 differ, name_splits 1 (baseline), no duplicates or unresolved symbols.

## 23. Progress: the FaceFX objects (w23, 2026-12-05)

Measured with `no_order_audit.py --objs build/link/plain --strategies smart_non_stray` on this branch's base
(`3864f0b594`) and after, with the libobjs and tu map of `claude/addr-parity`. FaceFX band: the annotated functions
placed in 0x00A08000..0x00A1C700.

**The objects.** FaceFX.lib's objects follow each other in pull order, each a contiguous .text run, and the library's
.rdata (class-name strings, vftables) and .bss (each class's `FxClass *` at 0x00C4BD40..0x00C4BDE0) come in the same
order, so every run is pinned by its data. Interleaved non-inline functions mean one object (FxAnimGroup's
`ConstructClassDesc` and vftable sit inside FxAnim's run and its rdata: one `FxAnim.cpp`), and a merge that changes
a caller's code means two (`FUN_00A0B7E0` stays its own unit: moved into FxActorInstance, two callers lose their
match). 35 objects: FxMemoryAllocationPolicy, FxName (with the FxString members: `FxName::GetAsString` is called
by the engine at 0x0084D4F0, so it is not a COMDAT, and the FxString code sits between FxName's), FxSDK, OC3Ent
(`FxLoadFromMemory`), FxActor (+ the actor list, the anim group list and node), FxAnimSet, FxChannelNodeState,
FxActorInstance, FxAnim (+ FxAnimGroup), FxClass, FxArchive (+ the directory), FxRefString, FxLinkFn (+ the node
pointer serializer and `FxLinkFnParameters::Serialize`), FxObject, FxNamedObject, FxFaceGraphNodeLink,
FxFaceGraphNodeUserProperty, FxFaceGraphNode, FxBone, FxBonePoseNode, FxCombinerNode, FxGenericTargetNode,
FxFaceGraph, FxAnimCurve, FxPhonemeMap, FxDeltaNode, FxRefObject, FxMorphTargetNode, FxEmotionsWeightNode,
FxCurrentTimeNode, FxMasterBoneList (+ `operator<<` 0x00A19920, which loads its `"FxMasterBoneList"` string),
FxCompiledFaceGraph (+ `Update` 0x00A19B60, from the node-type table at 0x00B57BAC on), FxArchiveStoreMemoryNoCopy,
and two objects with no data after it: `FxQuat.cpp` (the FxQuat/FxVec3 serializers; one or two objects, unknown)
and `FxAnimCurveKeys.cpp` (the key constructors, `operator=` and the key serializer 0x00A1C620).

**Restored** (by hand): FxString, FxList, FxAnimGroup, FxAnimGroupList, FxArchiveDirectory and
FxStringCopyConstruct merged and deleted, FxLinkDefs' annotated member moved, FxQuat.cpp new; FxArray.cpp's 53 functions went to the units of the objects
that place them, all but 3. 0x00A16010 is now annotated on `FxFaceGraphNodeHash::Insert` (FxFaceGraph's object);
`FxCompiledFaceGraphHash::Insert` is its fold, and still has to fold: with the hash-bucket appends defined in
`FxCompiledFaceGraph.cpp` its code changes and the measuring link split the address again (name_splits 2 -> 3),
so those appends stay in `FxArray.cpp`.

**How the template members merge.** Each FxArray member is an explicit specialization in our source; the original
emitted them from FaceFX's header templates. Same-unit knowledge decides where they can go: a member whose users
need the callee's body (the bone-weight and property storage destructors 0x00A0CCF0/0x00A140E0, called out of line
from two objects) gets the body as `inline __declspec(noinline)` in its class header, which every user sees, as in
the original. `FxArray.cpp` keeps what still compiles differently in its object's unit: the name-entry `Clear` and
`PushBack` (0x00A0EAB0/0x00A0EB00: with `Clear` defined in FxArchive.cpp, `Serialize` 0x00A0ECA0 swaps edx/edi;
not a declaration-count tie, `declcount_probe` finds none; inline/noinline do not help) and `ConstructAtFxBone`
0x00A14BB0 (FxBone.cpp's inline default constructor is inlined into it; non-inline it is not inlined into
`FxBone::CreateObject (0x00A149D0)`). `~FxArray<ClassVersion>` 0x00A09450 (in FxName's run, called only from FxArchive's unwind funclet)
stays a `__forceinline` in FxArchive.cpp: FxName.cpp does not use it.

| Metric (smart_non_stray) | base | after |
|---|---:|---:|
| FaceFX band: steps / Σ\|step\| / LIS of 586 | 343 / 26.1 MB / 348 | 286 / 12.5 MB / 445 |
| FaceFX band: in runs >= 4 / >= 16; exit shift | 187 / 0; -55,488 B | 251 / 32; -7,440 B |
| global in order / runs / runs>=16 / exact | 17,726 / 11,058 / 4,204 / 7 | 17,819 / 11,012 / 4,254 / 9 |
| Scaleform + libjpeg region: in order / exact | 3,150 / 0 | 3,253 / 4 |

Measuring link: 25,236 identical / 17 equivalent / 0 differs, name_splits 2 (the base's), no LNK4006; 592/592
FaceFX functions match; reach_compare over every includer of the changed headers (`FxArchive.h` `VersionSlot`,
`FxArray.h` helpers, `FxAnim.h`, `FxFaceGraphNodeUserProperty.h`): nothing lost by address.

Left: inside the units, VC8's emission passes: `FxLinkFn` (57 shift runs) emits each link class's small virtuals in
the first pass and its constructor/destructor later, the exe per class; likewise FxCompiledFaceGraph, FxArchive,
FxActor, FxAnim (17-23 runs each). The three `FxArray.cpp` members and 0x00A09450 need the original header-template
form. `FxLinkDefs.cpp` holds unannotated link definitions (`Reserve` of the archive, float, anim and bone arrays).
The engine-side FaceFX COMDATs (`FxWString.cpp`, `FxStringConstruct.cpp`, `FxAnimGroupNode::Construct` at
0x0084C660..0x0084E900) belong to the FacialAnim objects.

## 24. Progress: Scripting / Online / Input / Audio / GUI units and emitters (w23-tu-script, 2026-12-05)

Every touched file daochecked (all MATCH; InputMapper keeps its one registered NONMATCHING).

- **ScriptCommand object `0x0064DBA0..0x00679670`** (`src/Scripting/ScriptCommand.cpp`): `ScriptCommandCore.cpp` merged by
  hand (Core's preamble, then ScriptCommand's own declarations, functions in exe order, the four `MapWithDescriptor` statics
  last) and `Journal::SetStoryPlot` 0x0064DBA0 moved in; 698/698. The unit's `.CRT$XCU` is now GOG's: 4 live + 44 zero slots
  (k 4, c 11; the two files had 0+0 and 4+28). The scripted merge's "conflicts" were tool artefacts (it dropped all three
  placement `operator new` forms and `FirstObjectId`); the two `ScopedVisualEffectParams` were the same class (one kept). In
  one unit Core's `template __declspec(noinline) vector<unsigned>::size` instantiation forced the call out of line in
  `SETITEMMATERIALTYPE` and `DescribeGameDefinedStructure`, which inline it: dropped (no Core function needs it). The
  executor's `FixedArray<float>::At` specialization now sits at its address 0x00652550 and replaces Core's member-pointer
  emitter; `dao_emit_AutoLevelUpMessage_ctor` and `dao_emit_Token_destructor` are gone (`AutoLevelUpMessage(int)` stays `inline __declspec(noinline)`:
  GameModeExplore.cpp has an inline copy, and a plain definition beside that COMDAT is LNK2005 without `/FORCE`). Still in the unit for other objects: `EclipseGame::LaunchDebugServer` 0x004027F0 (EclipseGame_Main's object)
  and `ECString::Insert` 0x004C25D0 (ECString's), waiting on the address library's renames; `EffectMatcherVector::Insert`,
  `PushBack` and its count constructor (0x006709D0..0x00670B20) are also this object's (EffectMatcherVectorStl.cpp, written
  as `std::vector` instantiations).
- **Emitters removed** because the unit's own code emits the COMDAT: OnlineFeatures (EntitlementInfo/HttpRecord specials via
  the `vector<HttpRecord>`/`vector<PrereqItem>` members `queue.Clear` and the AddIn arrays instantiate; `IniFile()` via
  `Initialize`; `Attribute<bool>::GetText` via the vftable), ExploredAreaMap (the constructor news both minimap operations),
  InputWord, Event (and the stray declarations in InputMapper/RawInputWin32), OfferManager, ContentManager,
  GUIPaperdollScene. `GuiMovieViewCache.cpp` (two `WStringMap<GPtr<GFxMovieView>>` specializations with the header's bodies)
  dissolved into name-only annotations in ScaleformManager.cpp, whose constructors and destructor use them.
  `FreeFunctions.cpp`'s `Attribute<unsigned>::GetText` 0x004B1BF0 moved into ContentManager (its vftable is built there), which
  then emits `FormatUIntToWString` 0x004B1A90 itself; `Map<unsigned, void*>::FindValue` 0x0051F4F0 is GuiFSCommand's
  `Map<unsigned, FSCommandFn>::FindValue` (name-only there; Core/Map.cpp's emitter and ECDynArrayInstantiations.cpp's
  body-less declaration of it gone); `Attribute<float>::GetTypeTag`
  0x0072A510 moved to GUIDebugOptions as `inline __declspec(noinline)` (an ordinary definition gives OnShow register knowledge:
  `edx` kept across the call, exe `ebp`).
- **Head-morph map**: GOG's `Map` ctor 0x007BD6C0 unwinds its argument with `jmp 0x00538F30` (SynchSafePointer's release),
  so the value type is `SynchSafePointer<Morph>` as GUIPaperdollScene declares it; Core/Map.cpp's `RefHandle` copies of
  GetOrDefault/erase/Map/~Map/Insert (0x007B49D0..0x007BD920, all in GUIPaperdollScene's object) became name-only
  annotations on GUIPaperdollScene's own instances (Find 0x004FF0E0 keeps `RefHandle` in Map.cpp: MaterialObject's object).
- **Initializer ownership**: the 22 `g_floatyBatch*` arrays are initialized in Floaty's `.CRT$XCU` block (0x00AD2620..: 24
  live, after the two movie names), not FloatyLayer's (0x00AD08D0..: 10 live = four Map statics + six pools): moved;
  k is now GOG's in both (24, 10). GuiCommands' unused copy of GuiFSCommand's `s_guiContextName` (0x00C315CC) removed.

Kept, with the reason:

- `SmartData::ConvertBoolToString` 0x0073B050 in GUICharGen's unit compiles 26 bytes short: the body-less
  `template <> std::wstring::~basic_string();` in `VC8StringOperations.h`/`NameRegistry.h` (reached through
  `CharGenSelectAppearanceAndSoundSetMessage.h`, `CAppearance.h`) puts the `ss.str()` temporary's destructor out of line;
  the exe inlines it there, while GUICharGen's out-of-line 0x004C0DB0 calls are ECString destructors. Moves once those
  declarations give way to ECString's real destructor; `SmartData_Funcs.cpp` stays meanwhile.
- `GUIPaperdoll.cpp`'s by-value `StructReader::ReadList` emitter: MapTrail calls `ReadList(void*)` by value, 15 units
  declare `ReadList(void*, void*)`; both are 0x00456990 (measuring link: undefined name + two declarations without it).
- `SoundProjectMap.cpp`: `~SoundProjectMap` calls 0x005B8330, a jmp to 0x005B8120, a jmp to `ClearAndDeleteValues`
  0x005B7BC0; with the annotation in SoundManager.cpp the call resolves to 0x005B7BC0 directly. The two one-jump wrappers
  are undecompiled.
- ContentManager's `operator==` emitter (0x004A98A0): `ValidatePurchase` binds the header's `__cdecl` member `operator==`
  while the annotation is the free template's specialization (one address, two names; std::_Mismatch in CClientOptions
  uses the free one). `CoreStringPairArray.cpp` (0x005B7170) and FreeFunctions' 0x004A1CA0 / 0x00613AB0: their objects
  (SoundManager, OfferManager, DragonAgeGUISystem) build no use of those instances (fold survivors of other element types).
- The message `s_classInfo` blocks (`SetGameMode`..`OpenConsole` before `GameModeController::s_classInfo` 0x00C00B78,
  `RefreshCreditEntries`/`ShowCredits` before GameModePregame's, `GiftItem`..`AreaTransition` before GameModeGUI's) are in
  the GameMode objects' `.data`: their GetType moves are done; the data definitions still live in `src/Messaging`.
- GuiFSCommand's GOG block has 8 ordinary initializers: the four Map statics first (header statics), then `L"paperdoll"`
  and `L"player"` strings (the same pair AnimBaseWield, CCPlaceable, PortraitRenderer define: a header's statics), then
  `g_guiContextStack` and `s_guiContextName`.

Tooling found: the shared object cache served objects whose results did not match their sources (CCAreaPathing.cpp:
16 functions for a 14-function source, with `RandomSymmetric`/`RequestPath`, giving LNK4006 duplicates; ArrivalPoint.cpp
and CreaturePoolRef.cpp missing `Ensure` 0x0069FCC0, which broke the audit link). `--force` rebuilt them correctly under
the same content hash. A check (manifest results vs the source's annotations) catches it.

Measured on this branch after merging `claude/addr-parity` 1912ca6f90, against that head built alone (both with the
cache-poisoned objects rebuilt; `no_order_audit.py --strategies smart_non_stray`):

| | upstream head | after |
|---|---:|---:|
| measuring link identical / equivalent / differs | 25,236 / 17 / 0 | 25,236 / 17 / 0 |
| name_splits (both: Fesl 0x004409A0 + `ECDynArray<Waypoint>::s_default`) | 2 | 2 |
| exact VAs / in_order / runs / runs>=16 | 22 / 17,782 / 11,041 / 4,364 | 33 / 17,746 / 11,075 / 4,235 |
| misplaced_rank / in_file_oob / leading COMDATs | 1,353 / 5,239 / 128 (12,048 B) | 1,309 / 5,277 / 139 (11,456 B) |
| ScriptCommand object: files / in_order / in runs>=16 (695 fns) | 7 / 614 / 418 | 5 / 617 / 412 |

The global runs>=16 and in_order changes are outside these objects (each object's own counts move by a few): the
fold survivors the link keeps change with the object set, as in sections 9-15. The merged ScriptCommand unit emits in
more VC8 passes (in-file OOB +38), as the GUI merges did.

## 25. Progress: Game / World / AI units and emit helpers (w23-tu-gameworld, 2026-12-05)

Moved, each function 0 bytes differ in its new unit (daocheck of every touched file), pure link without `/FORCE`
SUCCESS, measuring link 0 differ / 0 LNK4006:

- CCCreature object `0x0069E480..0x006C21C0`: `StringHandlePair` (5, `Core/StringHandlePair.cpp` deleted),
  `CreaturePoolRef::Ensure`, `EffectGUIInfo::SyncFromEffect` + `CWalkHitInfo::CWalkHitInfo` (`GUI/EffectGUIInfo.cpp`
  deleted), SyncAlign's four (`Animation/SyncAlign.cpp` deleted, `SyncAlign::s_dwarfOffset` with them),
  `~CollisionOutputParameter` 0x0069F740 and `~PartLookAtController` 0x0069FC90 as name-only annotations (the unit
  emits them: CWalkHitInfo's constructor emits the base vftable; the unwind code calls the other), so their
  `dao_emit` wrappers and `Core/CollisionOutputParameter.cpp` are gone.
- CCArea pathing object: `RandomSymmetric` 0x0073D540 (with its seed) and `CCObject::RequestPath` 0x0073EA80 (with
  `g_requestPathStepScale`) into `World/CCAreaPathing.cpp`; `Game/FreeFunctions.cpp`, `Game/CCObjectPath.cpp` deleted.
- CreatureAbilities object: `GuiAbilityRecords::Find`/`FindPrereqRoot` (`GUI/GuiAbilityRecords.cpp` deleted),
  `DeletingMap<unsigned,Ability*>::DeleteAll` 0x0062B530 (name-only: `AbilityChains::Clear` calls it;
  `Core/DeletingMap.cpp` deleted), `DestroyerHelper<AbilityInstance>::Destroy` 0x0062A100 and
  `Destroyer::AddAbilityInstance` 0x0062CF10 (`Core/DestroyerHelper.cpp` deleted).
- `MovementPath::IsGoalFarFromCameraFocus` 0x007C4B80 into `Game/AI.cpp` (object `0x007C4970..0x007C4C30`).
- `Vector3::IsZeroXYZ` 0x0062EA50 opens CCParty's unit; `Core/GraphicsVectorArray.cpp` merged into `CDataArrays.cpp`
  (its `/Z7` was not needed; CDataArrays already held an unannotated `PushBack<PointUA4f>` copy); FormPackage's four and
  `s_slots` into `Resources/SpellRimSlots.cpp` after `KeyedEntryList::s_entries` (initializer order);
  `Core/ECStaticArray.cpp` and `FixedArray<void*>` Copy/copy-ctor into `CCPlaceable.cpp`,
  `FixedArray<unsigned>::Resize` 0x007CB2F0 into `MeleeRing.cpp`, `list<void*>::_Buynode` 0x006499B0 into
  `ClientAIMaster.cpp`.

Emit helpers removed in src/Game, src/World, src/AI (25 wrappers / member-pointer globals): every function they stood
for is still emitted by its unit's own code, or the real cause is in the source now (`0x005D0AB0` is
`Map<int,int>::FindValue`, which `GetRoomIdOfCell` calls; CCArea instantiates the generic `Map<int,TeamMap*>::FindValue`
instead of declaring a body-less specialization; the pointer `Attribute<T*>::GetText` copies in
`CCCreatureTextHelpers.cpp` were duplicates of `Data/Attribute.cpp`'s, and the annotated survivor 0x006BFB00 is a plain
specialization). Three stay, marked: `dao_emit_Plots_comdats`, `dao_emit_ArrivalPoint_dtor`,
`dao_emit_LocString_copy`. Their functions are also defined inline in `PlotManager.cpp`, `CCModule.cpp` and
`AttributeMemberLookup.cpp` (as plain definitions they are LNK2005 in the pure link, which the measuring link does not
catch): the original headers had them inline, and the caller that emitted the out-of-line copy in each object is not
known yet.

Not done (evidence): `vector<Elem8>::operator=` 0x004E7DE0 is `ECDynArray<ScriptVariableNames::Member>::operator=`,
called from `_Copy_opt`/`_Copy_backward_opt`/`fill<Slot*>` (0x004E7E00, 0x004E7E40, 0x004E8200) of
`vector<ScriptVariableNames::Slot>`. The entry-pool destructor at 0x004E7A20 and constructor at 0x004E8350 operate on
the same startup object at 0x00C30178. `CCCreatureStats` +
`CooldownEntry` still lose 11 functions merged. ECListTraversal's
`GetPrev`/`GetNext_0xC<Command*>` and `ECList<unsigned>::front` need `ECList.h` to carry the bodies (users declare body-less
`__declspec(noalias)` specializations). `ChunkPoolRecord8.cpp` (CCCreature's) carries its own body-less `std::vector`
declarations, which would change CCCreature's code.

| Metric (`smart_non_stray`, libobjs of `claude/addr-parity`) | base `1912ca6f90` | after `587cdbd2d8` |
|---|---:|---:|
| exact VAs (accidental) | 10 (5) | 40 (36) |
| in_order / runs>=16 / combined runs>=16 | 17,779 / 4,363 / 5,709 | 17,792 / 4,399 / 5,705 |
| misplaced_rank / stray / multi_tu (non-primary fns) | 1,356 / 157 / 232 (1,275) | 1,193 / 155 / 231 (1,269) |
| split_fragment TUs / in-file OOB (vc8 wave) | 155 / 5,244 (4,952) | 147 / 5,252 (4,952) |
| leading COMDATs | 126 / 12,016 B | 144 / 12,464 B |
| exact prefix from 0x00401000 | 10 fns / 384 B | 7 fns / 192 B (ICF survivor at 0x004010C0, §10: a link-wide tie-break that moves with the object count) |

pure link SUCCESS, measuring link 25,236 identical / 17 equivalent / 0 differ, LNK4006 0. name_splits 2 against baseline
1: the extra one is `ECDynArray<Pathfinding::Waypoint>::s_default` / `ECDynArray<Vector3>::s_default` at 0x00C4C0C4
(`AI/Path.cpp`, `Core/ECDynArray_Pathfinding.cpp`). It is already in the `claude/w23-tu-coreapp` measurement, and both
the old and the new `Path.cpp` bind it.

## 26. Progress: Scaleform movie root, sprite and action objects (w23, 2026-12-05)

Restored (each moved function daochecked, 0 bytes differ; 25,253 annotations before and after, none dropped or
duplicated). The object boundaries come from the function interleaving and the exe's callers (tu_map does not cut
middleware); `tools/tu_restore.py` ran on a local copy of the map with the three objects added, plus a local change
that keeps an annotation inside a definition (a local struct's members) with its enclosing function.

- **Text field object**: `GFx_StringToIMEStyleCategory` (0x0091FF20) and its two callers joined the unit;
  `GFxTextField.cpp` is gone. The lost `ebx` convention came from `__declspec(align(64))` on the zero origin in
  `getCharBoundaries`/`getExactCharBoundaries` (bisected by dropping functions from the unit: the helper matches
  with everything but those two). Any function with an aligned local (`align(16)` or `align(64)`, scalar or struct)
  makes VC8 drop the custom register conventions of every static helper of the unit, wherever it sits; a plain local
  does not. Without the declspec both functions keep the exe's `and esp,-64` frame (it comes from their other
  locals). Same family as the `__m128` rule in `dev/compiler_tips.md`.
- **Movie root object 0x0094D0E0..0x0095BA50** (`GFxMovieRoot.cpp`, 249 functions): the load queue entry and its
  preload/vars/XML/CSS tasks, the input-events queue, the mouse state, the IME DLL loader, the place/remove-object,
  background-color and swf-event tags, and the COMDATs the object emits first (shape-with-styles destructors, the
  font manager states' thunks, `GetTabIndex`, the `CreateCharacterInstance` fold). 12 files gone; the mouse state's
  `__forceinline` `GWeakPtr` conversion specialization and `intrin.h` are not needed.
- **Sprite object 0x00964D90..0x0096EB80** (`GFxSprite.cpp`, 206): sprite, sprite definition, movie clip object and
  prototype, the environment constructor pieces; 5 files gone with a `__forceinline GWeakPtr<GFxSprite>`
  specialization; 12 template COMDATs are name-only annotations the unit emits.
- **Action object 0x0092F920..0x009431C0** (`GFxAction.cpp`, 225): 13 files merged, 9 gone, 18 template COMDATs (four
  of them forced instantiations in `GHashTemplateInstantiations.cpp`) and about 20 emitters gone. Not merged yet:
  `GASEnvironment.cpp` and `GASActionBuffer.cpp`. In one unit `GAS_InvokeParsed` 0x009376C0 needs the body-less
  `Push<bool/double/GASString>` specializations (the exe calls them out of line there) that `GetMember` 0x009382C0
  must not see (the exe inlines `Push<GASString>` there): VC8's per-caller inline budget, which our source shapes do
  not reproduce yet. Also `CheckExceptions` swaps two `TryData` loads (4 bytes) and `FindLocal` binds
  `find_index_core` to the `GASFunctionRef` instance. The merge also needs `ParsePath` and the two
  `GAS_Invoke(const char *)` wrappers as ordinary definitions (they are copies in `GASEnvironment.cpp` now).
  The wide `GASEnvironment::CreateString` (0x0092FD10) is checked in `GFxAction.cpp` as
  `GASEnvironment::CreateString(const wchar_t *)`: daocheck binds a named annotation by the parameters written after
  the name, and otherwise ranks overloads by bytes and reference targets (`GASEnvironmentTextComdats.cpp` is gone).
- **Template COMDATs by natural use**: 23 more annotations left the holding files for the unit that surrounds them in
  the exe and emits them (checked per target; the rest stay). `GHashTemplateInstantiations.cpp` keeps 4
  (0x00919500, 0x00936910, 0x009388A0, 0x00961140).
- **Emitters**: 27 more deleted (each file daochecked without it); 18 files keep theirs.
- **0x0092B7C0** is `GFxMouseState::GetTopmostEntity`, not `GWeakPtr<GFxASCharacter>::operator GPtr`: its body is
  0x0096EF20's (`GetActiveEntity`, the entity at +0x10) at +0, both callers pass a mouse state (0x0092D8F4:
  `MovieRoot+0x8F8+idx*0x30`; 0x0096EFAC: the state just passed to `GetActiveEntity`), and the conversion is
  expanded inline in both accessors. The name-only annotation now sits in the text field unit, where the exe places
  it; the reference problem (the address library's name) shows on `GFx_GenerateMouseEvents` until the library
  renames it.

Measured on the full plain build of this branch's base (`7f1f47e1d6`, Scaleform files checked out) and after:
measuring link 25,235 identical / 17 equivalent / 0 differs and name_splits 2 in both (the two are not Scaleform:
0x004409A0 Fesl EASTL, 0x00C4C0C4 `ECDynArray<Waypoint>::s_default`), LNK4006 0.

| Metric (smart_non_stray) | base | after |
|---|---:|---:|
| global exact / in_order / runs>=16 | 11 / 17,712 / 4,223 | 14 / 17,824 / 4,182 |
| Scaleform + libjpeg: in order / runs>=16 / comb runs>=16 / net | 3,147 / 560 / 629 / -5,677 B | 3,234 / 558 / 624 / -6,029 B |
| Scaleform band 0x00909000..0x00A1D000: steps / Σ|step| / LIS (4,091 placed) | 1,703 / 111.5 MB / 2,786 | 1,663 / 149.5 MB / 2,870 |
| misplaced_rank / multi_tu objs (non-primary fns) | 1,233 / 232 (1,285) | 1,223 / 226 (1,260) |

The merged units order their functions as the exe does but VC8 emits a unit's header-inline COMDATs and template
instances in later passes, so the three units' wave OOB is 74/249, 61/208, 51/227 functions; Σ|step| grows because
those blocks now move as whole objects. The early band did not change in source (its Σ|step| moves with ICF keepers).

Found on the way, not Scaleform: the shared object cache served a `World/CCAreaPathing.cpp` object that defines
`RandomSymmetric`, `CCObject::RequestPath` and their globals (the source does not; LNK4006 x4 and a failed
no-/ORDER link until rebuilt with `build_objs --only ... --force`), so some cache entry does not match its key.

Left: `GASEnvironment.cpp` + `GASActionBuffer.cpp` into `GFxAction.cpp` (above); the fonts object
0x0095DD70..0x00964D00 (`GFxFontResource`, `GFxCompactedFont`, `GFxFontDataCompactedSwf/Gfx`,
`GFxPathDataDecoder`), the morph shape 0x0095BA50..0x0095DD50, the button 0x0096EB80.., and the rest of the band and
0x00416D60..0x0041CAD0 by the same method; 4 hash instantiations; 18 files' emitters; `ExeConstants.cpp` (its arrays
0x00B4..0x00B5 sit in the users' objects' `.rdata`: GASDate, the path decoder, the text field, the scale-9 grid,
the display context; the scalars at 0x00AE752C/0x00AE7540/0x00AF0E48 are pooled literals) and the glyph packer's
553 B table.

## 27. Progress: the Fesl library's objects restored (w23, 2026-12-05)

The Fesl band (0x0041CAD0..0x00443FC0) is five objects with code, found from the exe (dev/translation-units.md §6
table): each non-PCH `<exception>` user starts its `.data` with a `_bad_alloc_Message` pointer to "bad allocation",
and the band's `.data` holds nine such markers; within an object callees precede callers, so forward calls to
non-template functions mark boundaries; the `.CRT$XCU` order and the reversed code/data order of the TXN tables, the
global critical section, the static transports and the debug flag tie them into one core object. Restored, each in
exe order: `FeslCore.cpp` (0x0041CAD0..0x00431160, 92 files, 654 functions), `ConnectionManagerImpl.cpp`
(0x00431160..0x00436A50, 5 files), `TagArchive.cpp` (already one file), `AchievementManagerImpl.cpp`
(0x00436E80..0x00442230, 20 files) and `UserManagerImpl.cpp` (0x00442230..0x00443FC0, 5 files). The library flags are
`/Ob2 /GS- /GR- /DEASTL_USER_DEFINED_ALLOCATOR` (the user object `/Ob1`). 46 EASTL instances the units now emit
themselves moved out of the instantiation files (`AchievementListTemplates.cpp` and 9 other leftover files dissolved); 7 emitter
helpers removed. Left outside the units: `TransactorImpl::FUN_00429C00` (`TransactorImplTimeout.cpp`: registers differ in
the core unit, not a declaration-count tie), the explicit instances still in `AchievementContainerOps.cpp`,
`EASTLVector.cpp`, `EASTLVectorMap.cpp`, `AchievementManagerReset.cpp`, `AccountService.cpp` and `HandlerMap.cpp`, the
command-table initializers (`ChunkServiceCommands.cpp`, `LocationServiceCommands.cpp`) and the PoolNode deleting
destructor 0x00422490 (name-only in the user unit).

Measured with `no_order_audit.py --strategies smart_non_stray` (forced link; the base's World units define two globals
twice and leave one reference unresolved, not Fesl). Fesl sub-band, functions placed inside the band (ICF keepers
elsewhere excluded, as in §16):

| Metric (smart_non_stray) | base | after |
|---|---:|---:|
| Fesl shift steps / Σ\|step\| | 627 / 8.15 MB | 491 / 5.73 MB |
| Fesl in-order chain (LIS) of 1,150 | 539 | 765 |
| core / connection / achievement LIS | 357 / 87 / 49 | 466 / 125 / 130 |
| global annotated in order / runs>=16 / exact | 17,710 / 4,178 / 13 | 17,967 / 4,476 / 24 |

Measuring link: 25,234 identical / 17 equivalent / 0 differ; name_splits 1 (the base's 2 included 0x004409A0, now
`eastl::uninitialized_copy_impl` under one name); LNK4006 only the base's four World duplicates. What remains in the
band is VC8's emission order inside each unit (inline COMDATs come out where first needed, templates at the end).

## 28. Progress: FacialAnimation's FaceFX members, PhysicsTrigger, FxArchive/FxName, third pass (w24-tu-anim3, 2026-12-05)

Measured on this branch's base (`3a98271d1c`) and after, both with the same `--libobjs` copy and tu map
(`no_order_audit.py --strategies smart_non_stray`). Measuring link before and after: 25,237 identical / 17 equivalent
/ 0 differs, name_splits 1 (Fesl 0x004409A0, pre-existing), no LNK4006; pure link succeeds without `/FORCE`.

| | before | after |
|---|---:|---:|
| exact / in_order / runs / runs>=16 / comb runs>=16 | 28 / 17,955 / 10,979 / 4,388 / 5,771 | 16 / 17,956 / 10,952 / 4,381 / 5,779 |
| Anim/Physics band: in_order / runs>=16 / comb runs>=16 / net shift | 1,162 / 158 / 206 / -12,416 B | 1,172 / 179 / 236 / -7,936 B |
| our objects over 0x0084C600..0x008514F0 (FacialAnimation) / lockstep pairs | 6 / 27 | 3 / 29 |
| our objects over 0x00838CC0..0x0083A0A0 (PhysicsTrigger, PhysicsObject) / lockstep pairs | 2 / 21 | 2 / 22 |
| our objects over 0x00A08B00..0x00A0A000 (FxName) and 0x00A0D000..0x00A10000 (FxArchive ...) | 4, 5 | 3, 4 |

The exact count (23 of the base's 28 accidental) and the leading-COMDAT total (123 -> 138, all in units this branch
did not touch: InputMapper, CD3DEnumeration, ShadowMaps, FixedJointPrototype, ObjectBlueprint) move with the ICF
survivors of a changed object set, as in sections 17-24.

- **FacialAnimation objects hold the SDK's string code.** `FxWString::WidenChars`/`FxWString(const char *)`/
  `~FxWString` (0x0084C660..0x0084C6F0) sit between `FacialAnimationManager::Free` and `Initialize`, and
  `FxString(unsigned)`, `FxString(const char *, unsigned)`, `Substring`, `ToWide` (0x0084C8D0..0x0084CA90) between
  `CreateFxAnimSet` and `UpdatePlayers`: `FacialAnimationBlueprint`'s constructor is their only engine caller, and
  FaceFX.lib's objects (FxSDK, FxRefString, the link functions, FxEmotionsWeightNode ...) call this object's copies:
  the SDK's header code, emitted by the first object in link order that used it. `FxAnimGroupNode::Construct`
  0x0084E900 likewise sits in FacialAnimationPlayer's object (SeekAnimation calls it; FxActor and FxActorInstance call
  the same copy). Defined in those units; FxWString.cpp, FxStringConstruct.cpp and FxAnimGroupNode.cpp deleted. The object
  emits the FxWString members in exe order (`emit_order.py`); `ToWide` comes a pass early and `FxString(const char *,
  unsigned)`/`Substring` a pass late (after `UpdatePlayers`): in the original these were template instances
  (`FxArrayBase<char>`'s `__forceinline` helpers, instances here, defer the constructors). 0x0084C650 (`jmp
  FxFree`, called from FaceFX's unwind funclets) is `FxUseAllocator::operator delete` emitted by the same object; the
  address library calls it `FxFree`, so it stays unannotated.
- **PhysicsTrigger is one object 0x00838CC0..0x00838FF0.** tu_map cut it at NxUserTriggerReport's deleting destructor
  0x00838E60; the functions after it are the same object's: onTrigger's only out-of-line helper `~TriggerEventObj`
  0x00838DD0 sits before the cut, TriggerEventObjImp's vftable 0x00B27780 (built by onTrigger) follows PhysicsTrigger's
  in one `.rdata` run, and the deleting destructor 0x00838E90 needs the vftable the constructor 0x00838DE0 emits.
  GetActorUserData, the deleting destructor and onTrigger moved from PhysicsObject.cpp (no `.CRT$XCU` in either).
- **FxArchive's name-entry members.** `FxArray<NameEntry>::Clear` 0x00A0EAB0 and `PushBack` 0x00A0EB00 are in
  FxArchive.cpp. The edx/edi swap in `Serialize` 0x00A0ECA0 (section 23) was the separate-unit source: with Clear in the
  unit, Serialize matches in its plain form (set the temporary's capacity and count, then `FxSwap` the three fields)
  without the four `_ReadWriteBarrier()`s.
- **0x00A09450 is `FxArray<FxUnknown_00A09060::Entry>::~FxArray`** in FxName's object: `~FxUnknown_00A09060`
  0x00A09D00 passes it to `__ehvec_dtor` right after the array's default constructor closure 0x00A09440; the
  ClassVersion and hash-bucket destructors fold into it. The bucket array's constructor, destructor and append helper
  (copied in FxArray.cpp and FxFaceGraph.cpp) are now defined once in `FxUnknown_00A09060.h`.
- **FxLinkDefs.cpp dissolved.** Its `Reserve` definitions were referenced only by the inlined `FxArray(unsigned)`
  constructors' discarded COMDATs: `FxArray<FxArchive *>::Reserve` went to FxArchive.cpp, `FxArray<float>::Reserve`
  to FxLinkFn.cpp beside `FxArray<unsigned int>::Reserve` 0x00A10B20 (the word-array body they fold into); the FxAnim
  and FxBone ones had no user.

Not done, with the reason:

- `ConstructAtFxBone` 0x00A14BB0 (FxBone's object) stays in FxArray.cpp: in FxBone.cpp VC8 inlines `FxBone::FxBone()`
  into it wherever the definition sits (also as a function template instance), while the exe calls 0x00A148D0 there
  and inlines it into `FxBone::CreateObject` in the same object. The folded hash-bucket appends stay too: in FxFaceGraph.cpp
  (with or without `__declspec(noinline)`) `FxFaceGraphNodeHash::Insert` 0x00A16010 keeps esi = 0 across the append.
- `VariableSetPool.h` -> `ChunkPool.h` (b45b8ff997, reverted in 5d4add877d): PhysicsScene matches 159/159 with
  `ChunkPool<T>` (Allocate = `Acquire`, the construct-in-place member = `AcquireAndInit`, the library's names), but
  removing VariableSetPool's declarations from CCCreature.cpp's include closure puts that unit on the one count where
  `CCCreature::ReapplyGoreThreshold` 0x006B19B0 (dev/decl-count-flaky.txt) swaps its edi/ebp spill slots
  (`declcount_probe --at top`: k = 1..37 and 41..63 match, k = 0 does not). Re-apply it with a NONMATCHING
  registration of 0x006B19B0 (4 bytes, two stack slots swapped consistently) in src/Game.
- `DirectoryEntry::DirectoryEntry()`: the real form is the in-class inline constructor in
  `ECFileAccess/DirectoryEntry.h` (out of line only where VC8 declines to inline it: 0x00401C50, EclipseGame_Main's
  COMDAT, called by DirectorySource::Empty), but that definition collides (C2084) with every private copy, so the 16
  copies go in the same change: Resources (Aliases, DirectorySource, ECFileAccess, FileAccess) and App
  (CClientExoApp, CClientOptions, EclipseGame_Main, EngineServices), Game (CAppearance), GUI (Command,
  GUICommunityFeatures, GUIPaperdoll, GUIPaperdollScene, GUIScreenshots), Save (SaveGame, SaveLoadProxy).
- STL holding units: `list<void *>::push_back`'s exe copy 0x0054B3E0 is in Object's object (0x00542610..0x00559D60,
  src/Rendering/Object.cpp; its first callers there are CollectNodes 0x0054B4A0 and SetFacialAnimationPlayer), a
  fold of the pointer lists' push_back, not AnimationManager's, EclipseGame_Main's or Cutscene's. Its users in this
  tree are AnimationManager, EclipseGame_Main and Cutscene: without AnimationManager.h's body-less specialization
  each inlines it (AddEvent 0x0080EFF0, ActionLinkToActor::CollectDependencies 0x007D7210 differ), so the declaration
  gives way to `template __declspec(noinline)` instantiations in those three units together (two outside this
  scope); STL_unit_01's instantiation then goes. `ECList<void *>::erase` 0x0062ABC0 and the `pair` constructor
  (STL_unit_02.cpp) belong to CreatureAbilities' object (src/Game); `ECList<DirectoryEntry>::front` 0x005D7080
  (STL_unit_01.cpp) to CClientExoApp's (src/App).
