# Third-Party Libraries (`NxuStream2`, `libcpmt`, `libcmt`, `libobjs`) & SafeSEH Audit

**Date:** 2026-12-05  
**Baseline inspected (read-only):** `C:\project\DAODecomp-addr-parity\build\pure-exe\DAOrigins.map` / `DAOrigins.exe` / `libobjs/placement.json` / `link.rsp` and `build/link/pure/{layout-w10.json, pe-w10.json/pe_compare.json}` vs GOG `DAOrigins.exe` (1.05.13263.0) + `DAOAddressLibrary/data/addresses.csv`.

---

## Executive Summary (Headline Findings)

1. **`NxuStream2` is NOT `-9.4 KB` missing — it is `99.35%` byte-for-byte identical to GOG (`278,412 B` linked vs `279,420 B` GOG, net `-1,008 B`).**
   - Naive basename attribution in `DAOrigins.map` miscounts `nxustream2` because `libmembers.py` names long-name archive members `000-m.obj`, `008-m.obj`, `018-m.obj`, etc. identically across `libobjs/{nxustream2,libcpmt,libcmt,tinyxml}`. Resolving every symbol via each `.obj`'s COFF symbol table accounts for all `278,412 B`.
   - **1,037 / 1,042** GOG `NxuStream2` functions (`277,596 / 279,420 B`) match `nxustream2-2.8.1-O2Ob1.lib` byte-for-byte (with `/O2 /Ob1 /DWIN32 /DNDEBUG`; `nxustream2-2.8.1-O2.lib` adds **0** unique matches).
   - The **only 5 differing/missing functions (`1,824 B`)** stem from a single BioWare local performance patch in **`NXU_tinyxmlparser.cpp`** (calling `reserve(32)` in `ReadName`/`ReadText`, and building the closing tag in `TiXmlElement::Parse` via `static` string + `NXU::operator+`, which keeps the 2 `NXU_tinystr.obj` `operator+` overloads alive).
   - Separately, `libmembers.py`'s `if any(o < 3 for o in roffs): continue` skips **30 exact-matching `NxuStream2` functions (`1,648 B`)** from `/ORDER` placement (e.g., `NXU::fstring` `0x008B6F10` lands at `0x00A51440`).

2. **SMOKING GUN in `libmembers.py`: `RANGES["libcpmt"]` overlaps `NxuStream2`, pulling 3 phantom `libcpmt` objects (`+8,006 B` `.text`, `+402 B` `.text$x`, `+196 B` `.text$yc`, `+70 B` `.text$yd`, `+10` SafeSEH handlers, `+860 B` `.data`, `+436 B` `.bss`).**
   - `tools/link/libmembers.py` sets `"libcpmt": (0x0089B990, 0x008E0DCB)` even though GOG's `libcpmt` starts at **`0x008DFD0C`** (`0x0089B990..0x008DFD0C` is `NxuStream2`).
   - That false-matches `cerr.obj` (`000-m.obj`, `key=0x008C9290`), `ushcerr.obj` (`018-m.obj`, `key=0x008D8820`), and `iostream.obj` (`008-m.obj`, `key=0x008E021F`) via generic tiny COMDAT stubs (`by_name=False`). Because `cerr.obj` and `ushcerr.obj` carry `.CRT$XCC` dynamic initializers, passing them as explicit `.obj` files forces `link.exe` to retain `std::basic_filebuf<char>`, `std::basic_filebuf<unsigned short>`, `ushiostr.obj`, `wlocale.obj`, and `xlocale.obj` — **none of which exist in GOG `DAOrigins.exe`**.

3. **`LIBCMT:constpow.obj` is NOT extra `.data` — its 700 B (`__pow10pos` + `__pow10neg`) match GOG `.data` at `0x00C167B0` byte-for-byte.**
   - It appears as `LIBCMT:constpow.obj` (rather than a placed `libobj`) solely because it is data-only (no `.text` section) and is referenced by placed `strgtold.obj`, `wstrgtold.obj`, and `x10fout.obj`.
   - Total `libcmt` `.text` is **`165,976 B` vs GOG `165,713 B` (`+263 B`, `+0.16%`)**; the `LIBCMT:*` / `zlib:*` objects pulled directly from `.lib` are either data-only or belong to GOG's late post-middleware pass (`0x00A6E230..0x00A6E98F`), which lies outside `libmembers.py`'s `RANGES`.

4. **SafeSEH `.rdata$sxdata` and `.text$x` exact accounting:**
   - **`.rdata$sxdata`**: GOG has **4,366** entries (`17,464 B`, `0x00B8EC30..0x00B93068`); our pure exe has **4,410** entries (`17,640 B`, **`+44` handlers / `+176 B`**):
     - `CRT_main_text`: **5 vs 5** (`0` diff)
     - `libcmt` (`.text$x`): **1 vs 1** (`0` diff)
     - `libcpmt` real (`locale0` 4 + `string` 1): **5 vs 5** (`0` diff)
     - `libcpmt` phantom (`ushcerr.obj` 7 + `cerr.obj` 3): **`+10` handlers (`+40 B`)**
     - `nxustream2`: **103 vs 105** (`-2` handlers / `-8 B`, ICF/patched `TiXmlElement::Parse`)
     - `tinyxml`: **17 vs 19** (`-2` handlers / `-8 B`)
     - `engine`: **4,269 vs 4,231** (**`+38` handlers / `+152 B`**)
   - **`.text$x`**: GOG `0x00A6E9A0..0x00ACE0C0` = **`390,944 B`**; our pure exe = **`392,919 B`** (**`+1,975 B`** total, of which **`+402 B`** is phantom `cerr.obj` + `ushcerr.obj`, leaving **`+1,573 B`** in engine/third-party unwind funclets).

---

## 1. Third-Party Library `.text` Parity Summary

| Library | GOG `.text` Range | GOG `.text` | Our `.text` (COFF-attributed) | Diff | Status |
|---|---|---:|---:|---:|---|
| **TinyXML 2.5.3** | `0x004B50F0..0x004B8AE0` (101 fns) | `14,832 B` | `14,848 B` | `+16 B` | Near-exact (`+0.11%`) |
| **zlib 1.2.3** | `0x0083AEC0..0x00840B00` + `0x00A6E230..0x00A6E25C` | `23,660 B` | `23,651 B` | `-9 B` | Near-exact (`-0.04%`; `zutil.obj` unplaced due to late range) |
| **expat 1.95.7** | `0x00852850..0x00865210` (257 fns) | `76,224 B` | `76,224 B` | **`0 B`** | **Exact** |
| **NxuStream2 2.8.1** | `0x0089B990..0x008DFD0C` (1,042 fns) | `279,420 B` | `278,412 B` | `-1,008 B` | **99.35% byte-exact** (3 patched TinyXML fns + 2 `operator+`) |
| **libcpmt** | `0x008DFD0C..0x008E0DCB` (53 fns) | `4,287 B` | `12,350 B` | **`+8,063 B`** | **BUG:** `cerr.obj` + `ushcerr.obj` (`+8,006 B` phantom); real = `4,344 B` (`+57 B`) |
| **libcmt** | `0x008E0DCB..0x00908DE8` + `0x00A6E25C..0x00A6E990` | `165,713 B` | `165,976 B` | `+263 B` | Near-exact (`+0.16%`; 14 late/KB971090 objs unplaced) |
| **libjpeg 6b** | `0x009F4800..0x00A08470` (293 fns) | `81,008 B` | `80,992 B` | `-16 B` | Near-exact (`-0.02%`) |

*(Note: GOG also has `0x00A1C570 NXU::NxJointLimitSoftDesc::NxJointLimitSoftDesc` outside the main `NxuStream2` block as a single inline COMDAT instantiated in a late engine/PhysX TU.)*

---

## 2. Deep-Dive: `NxuStream2` (`0x0089B990..0x008DFD0C`)

### 2.1 Per-Object Accounting (21 Archive Members)

Our build links `third_party/built/nxustream2-2.8.1-O2Ob1.lib` (21 `.obj` members; 20 placed by `libmembers.py`, 1 data-only member `NXU_tinyxmlerror.obj` pulled from `.lib`).

| Member `.obj` | GOG `.text` (matched) | Our `.text` | Our `.text$x` | Our `.rdata` | Our `.data` | Our `.bss` | Notes |
|---|---:|---:|---:|---:|---:|---:|---|
| `NXU_schema.obj` | `106,208 B` | `106,160 B` | `2,208 B` | `16,328 B` | `328 B` | `0 B` | 379 fns exact |
| `NXU_ColladaImport.obj` | `40,512 B` | `40,928 B` | `1,440 B` | `3,864 B` | `1,272 B` | `0 B` | 152 fns exact |
| `NXU_PhysicsInstantiator.obj` | `30,144 B` | `30,224 B` | `665 B` | `1,088 B` | `48 B` | `0 B` | 18 fns exact |
| `NXU_SchemaStream.obj` | `23,536 B` | `23,600 B` | `336 B` | `1,384 B` | `1 B` | `0 B` | 133 fns exact |
| `NXU_hull.obj` | `21,552 B` | `21,518 B` | `259 B` | `56 B` | `24 B` | `152 B` | 68 fns exact |
| `NXU_ColladaExport.obj` | `10,880 B` | `10,880 B` | `0 B` | `7,952 B` | `0 B` | `3,096 B` | 21 fns exact |
| `NXU_customcopy.obj` | `10,480 B` | `10,480 B` | `256 B` | `200 B` | `3 B` | `0 B` | 61 fns exact |
| `NXU_PhysicsExport.obj` | `7,744 B` | `7,744 B` | `560 B` | `112 B` | `0 B` | `0 B` | 8 fns exact |
| `NXU_tinyxmlparser.obj` | `7,628 B` (+`1,504 B` diff) | `7,868 B` | `324 B` | `1,360 B` | `279 B` | `0 B` | **3 BioWare-patched fns** |
| `NXU_tinyxml.obj` | `5,904 B` | `5,920 B` | `504 B` | `284 B` | `65 B` | `0 B` | 52 fns exact |
| `NXU_Asc2Bin.obj` | `3,216 B` | `3,216 B` | `0 B` | `60 B` | `0 B` | `0 B` | 10 fns exact |
| `NXU_helper.obj` | `3,120 B` | `3,136 B` | `304 B` | `136 B` | `0 B` | `5,140 B` | 10 fns exact |
| `NXU_Geometry.obj` | `3,088 B` | `3,088 B` | `0 B` | `0 B` | `0 B` | `0 B` | 10 fns exact |
| `NXU_File.obj` | `1,328 B` | `1,328 B` | `0 B` | `0 B` | `0 B` | `0 B` | 14 fns exact |
| `NXU_tinystr.obj` | `800 B` (+`320 B` missing) | `480 B` | `56 B` | `4 B` | `0 B` | `12 B` | **2 `operator+` stripped** |
| `NXU_string.obj` | `752 B` | `752 B` | `0 B` | `0 B` | `0 B` | `36 B` | 7 fns exact |
| `NXU_Streaming.obj` | `720 B` | `786 B` | `35 B` | `168 B` | `128 B` | `0 B` | 16 fns exact |
| `NXU_cooking.obj` | `304 B` | `304 B` | `0 B` | `0 B` | `0 B` | `4 B` | 7 fns exact |
| `NXU_tinyxmlerror.obj` | `0 B` | `0 B` | `0 B` | `396 B` | `64 B` | `0 B` | Data-only (pulled from `.lib`) |
| `NXU_GraphicsMesh.obj` | `0 B` | `0 B` | `0 B` | `44 B` | `0 B` | `0 B` | Unused in GOG; 1 stub match |
| `NXU_ScaledCopy.obj` | `0 B` | `0 B` | `0 B` | `0 B` | `0 B` | `0 B` | Unused in GOG; 1 stub match |
| **Total** | **`277,596 B` matched + `1,824 B` diff/miss = `279,420 B`** | **`278,412 B`** | **`6,947 B`** | **`33,436 B`** | **`2,212 B`** | **`8,440 B`** | |

*(Our `278,412 B` includes `3,360 B` of `Nx*Desc` inline PhysX header methods like `NxWheelShapeDesc::isValid` (`880 B`), `NxHeightFieldShapeDesc::isValid` (`640 B`), and `NxSceneDesc::operator=` (`320 B`) emitted into `NXU_schema.obj` / `NXU_PhysicsInstantiator.obj` — which are also inside GOG's `0x0089B990..0x008DFD0C` span.)*

### 2.2 The Only 5 Differing / Missing `NxuStream2` Functions (`1,824 B` Total)

1. **`0x008DE5A0` `NXU::TiXmlBase::ReadName` (`144 B` GOG vs `128 B` ours):**  
   GOG inserts `name->reserve(32)` (`push 0x20; mov ecx, edi; call 0x8ddea0`) immediately after `*name = "";`.
2. **`0x008DEE90` `NXU::TiXmlBase::ReadText` (`464 B` GOG vs `448 B` ours):**  
   GOG inserts `text->reserve(32)` (`push 0x20; mov ecx, ebp; call 0x8ddea0`) immediately after `*text = "";`.
3. **`0x008DF220` `NXU::TiXmlElement::Parse` (`896 B` GOG vs `912 B` ours):**  
   GOG constructs the closing tag using a function-local `static TiXmlString` (at `0x00C3EC64` with `atexit` registration) and `"</" + value + ">"` via the two `NXU::operator+` overloads, whereas stock PhysX 2.8.1 `NXU_tinyxmlparser.cpp` builds a stack `TiXmlString` with `+=`.
4. **`0x008DE080` `NXU::operator+(const TiXmlString &, const char *)` (`160 B`)** & **`0x008DE120` `NXU::operator+(const char *, const TiXmlString &)` (`160 B`)** in `NXU_tinystr.obj`:  
   Both match `nxustream2-2.8.1-O2Ob1.lib` byte-for-byte, and in GOG are called **exclusively** by `0x008DF220` (`0x008DF30D` and `0x008DF325`). Because our unpatched `TiXmlElement::Parse` doesn't call them, `/OPT:REF` strips both (`-320 B`).

### 2.3 `libmembers.py` Early-Relocation Ordering Miss (30 `NxuStream2` Functions, `1,648 B`)

In `tools/link/libmembers.py:123`:
```python
if any(o < 3 for o in roffs):
    continue
```
This skips **30 exact-matching `NxuStream2` functions (`1,648 B`)** whose first 3 bytes contain a relocation (e.g., `0x008B6F10 NXU::fstring`, `336 B`, starts with `A1 <imm32>` `mov eax, [g_bufIdx]` -> reloc at offset 1; `0x008BEF50 NXU::SaveCollada::fstring`, `288 B`). They still link cleanly, but without `/ORDER` entries they drift out of the `NxuStream2` region (e.g., `NXU::fstring` lands at `0x00A51440`).

---

## 3. Deep-Dive: `libcpmt`, `libcmt`, `constpow.obj`, and `libobjs`

### 3.1 `libcpmt` Phantom Pull Bug (`+8,006 B` `.text`, `+10` SafeSEH Handlers)

`tools/link/libmembers.py:33` defines:
```python
"libcpmt": (0x0089B990, 0x008E0DCB),
```
GOG's actual `libcpmt` block is **`0x008DFD0C..0x008E0DCB`** (`4,287 B`, 53 functions, starting at `std::_String_base::_Xlen` and ending at `_Atexit`). Everything before `0x008DFD0C` is `NxuStream2`.

Because of the wide lower bound, 3 `libcpmt` objects matched generic tiny COMDAT stubs (`by_name=False`) and were placed directly on the `link.exe` command line:

| Placed `libobj` | Real `libcpmt.lib` Member | False Match `key` | `.CRT` Section | Extra `.text` | Extra `.text$x` | Extra `.text$yc`/`.yd` | Extra `.rdata`+`$r` | Extra `.data`/`.bss` | Extra SafeSEH |
|---|---|---|---|---:|---:|---:|---:|---:|---:|
| `000-m.obj` | `cerr.obj` | `0x008C9290` (`NXU_ColladaExport`) | `.CRT$XCC` (16 B) | `2,716 B` (30 fns) | `127 B` | `94 B` / `30 B` | `272 B` | `540 B` / `152 B` | `+3` |
| `018-m.obj` | `ushcerr.obj` | `0x008D8820` (`NXU_Streaming`) | `.CRT$XCC` (16 B) | `5,290 B` (79 fns) | `275 B` | `102 B` / `40 B` | `760 B` | `296 B` / `156 B` | `+7` |
| `008-m.obj` | `iostream.obj` | `0x008E021F` (`locale::_Locimp` dtor) | none | `0 B` | `0 B` | `0 B` / `0 B` | `0 B` | `12 B` / `0 B` | `0` |
| *(transitive)* | `libcpmt:{ushiostr,wlocale,xlocale}.obj` | pulled by `cerr`/`ushcerr` | — | `0 B` | `0 B` | `0 B` / `0 B` | `0 B` | `12 B` / `128 B` | `0` |
| **Total Phantom** | | | **`.CRT$XCC` +32 B** | **`8,006 B`** | **`402 B`** | **`196 B` / `70 B`** | **`1,032 B`** | **`860 B` / `436 B`** | **`+10`** |

Removing these 3 phantom members reduces our `libcpmt` `.text` from `12,350 B` to **`4,344 B` vs GOG `4,287 B`** (`+57 B`), eliminates **196 B of the +246 B `.text$yc` excess**, eliminates **70 B of the +224 B `.text$yd` excess**, and eliminates **10 phantom SafeSEH handlers**.

### 3.2 `LIBCMT:constpow.obj` and Non-Placed `LIBCMT:*` Objects

- **`LIBCMT:constpow.obj` (`__pow10pos` at `0003:0002E8D8`, `__pow10neg` at `0003:0002EA38`):**
  - Actual object `.data` size is **`700 B`** (`350 B` + `2 B` align + `350 B` = `702 B`).
  - **Exact 700-byte match in GOG `.data` at `0x00C167B0` (offset `0x267B0`).**
  - Referenced by 3 placed `libcmt` objects: `strgtold.obj` (`847-m.obj`), `wstrgtold.obj` (`848-m.obj`), and `x10fout.obj` (`850-m.obj`).
  - Why it appeared as `744 B` in map-delta scans: `__pow10neg` is the last exported symbol before `.bss` (`0003:0002EBC0`); the final `42 B` (`0x2EB96..0x2EBC0`) is an unnamed static `.data` pointer table (`{".cmd", ".bat", ".exe", ".com"}` pointing to `0x00B3CED8..0x00B3CEF0` in `110-m.obj`), not `constpow.obj`.
  - Similarly, `LIBCMT:txtmode.obj` (`__fmode`) is only `4 B` in `.bss`; the `816 B` gap before `__pmatherr` (`<common>`) is static unexported `.bss` from earlier objects.
- **Why 31 `LIBCMT:*` objects appear directly from `libcmt.lib` (not `libobjs/libcmt/`):**
  1. **17 data-only CRT objects** (no `.text` section, so `libmembers.py` skips them): `constpow.obj` (700 B `.data`), `atan_table.obj` (7,456 B `.rdata`), `nlsdata2.obj` (292 B `.data`, 52 B `.bss`), `strftime.obj` (224 B `.rdata`, 188 B `.data`), `days.obj` (116 B `.data`), `gs_cookie.obj` (20 B `.data`), `huge.obj` (16 B `.data`), `nlsdata1.obj` (12 B `.data`), `glstatus.obj` (8 B `.data`), `txtmode.obj`, `ncommode.obj`, `_newmode.obj`, `outputformat.obj`, `crt0init.obj`, `loadcfg.obj`, `tlssup.obj`, `initcoll.obj`. All verified present in GOG.
  2. **14 code objects (`2,568 B` `.text`)**: `exp_pentium4.obj` (`704 B`), `ftime64.obj` (`338 B`), `gs_report.obj` (`260 B`), `floor.obj` (`211 B`), `ceil.obj` (`209 B`), `towupper.obj` (`191 B`), `longjmp.obj` (`177 B`), `87ctran.obj` (`144 B`), `setjmp3.obj` (`124 B`), `sehsupp.obj` (`84 B`), `strspn.obj` (`70 B`), `ldiv.obj` (`26 B`), `secchk.obj` (`15 B`), `delete2.obj` (`15 B`).  
     Many of these (`setjmp3`, `longjmp`, `towupper`, `87ctran`, `exp_pentium4`, `strspn`, plus `zlib:zutil.obj`) live in GOG's **late post-middleware pass `0x00A6E230..0x00A6E98F` (`1,888 B`)**, outside `RANGES["libcmt"] = (0x008E0DCB, 0x00909000)` and `RANGES["zlib"] = (0x0083A000, 0x00852000)`. The rest (`gs_report`, `secchk`, `ftime64`, `floor`, `ceil`, `sehsupp`, `ldiv`, `delete2`) missed `libmembers.py` due to offset `< 3` relocations or minor KB971090 diffs.
- **2 dropped `libcmt` placed members (`pure_link.py` collision filter — both intentional):**
  - `169-m.obj` (`new.obj`): strong `operator new` (`??2@YAPAXI@Z`) collides with the engine's custom allocator in `IPlatform.cpp.obj` (`0x004141F0`).
  - `150-m.obj` (`freea.obj`): strong `__freea` collides with `SELECT_ANY` `__freea` in `335-m.obj`.
- **Verified `by_name=False` placed `libcmt` objects (26 total):** Unlike `libcpmt`, none of the 26 carry `.CRT$X*` initializers; only 12 actually contribute linked code (`5,510 B` total, all genuine CRT routines such as `_fgetc`, `ehvecctr`, `ehvccctr`, `initsect`, `log/acos/cos/tan/sin/asin_pentium4`, `__fptrap`).

---

## 4. Deep-Dive: SafeSEH `.rdata$sxdata` and `.text$x`

*(Note: GOG's `LOAD_CONFIG.SEHandlerTable` was zeroed (`SEHandlerCount=4`) by DRM/GOG post-processing, but the full VC8 SafeSEH table remains intact in GOG `.rdata` at `0x00B8EC30..0x00B93068`, directly between `.rdata$r` and `.rtc$IAA`/`.xdata$x`.)*

### 4.1 `.rdata$sxdata` Handler Counts by Source

| Source | GOG Handlers | Our Handlers | Diff (Handlers / Bytes) | Root Cause |
|---|---:|---:|---:|---|
| **CRT main `.text`** (`_except_handler4`, `CatchGuardHandler`, `TranslatorGuardHandler`, `_unwind_handler4`, `_unwind_handler`) | `5` | `5` | **`0`** (`0 B`) | Exact |
| **`libcmt` (`.text$x`)** | `1` | `1` | **`0`** (`0 B`) | Exact |
| **`libcpmt` real** (`locale0.obj` 4 + `string.obj` 1) | `5` | `5` | **`0`** (`0 B`) | Exact |
| **`libcpmt` phantom** (`ushcerr.obj` 7 + `cerr.obj` 3) | `0` | `10` | **`+10`** (`+40 B`) | `libmembers.py` `RANGES["libcpmt"]` bug (§3.1) |
| **`nxustream2`** | `105` | `103` | **`-2`** (`-8 B`) | ICF folding / patched `NXU::TiXmlElement::Parse` |
| **`tinyxml`** | `19` | `17` | **`-2`** (`-8 B`) | ICF folding with `NXU_tinyxml` identical EH handlers |
| **Engine (`.cpp.obj`)** | `4,231` | `4,269` | **`+38`** (`+152 B`) | Remaining engine/COMDAT EH diffs & extra un-folded COMDATs |
| **Total `.rdata$sxdata`** | **`4,366` (`17,464 B`)** | **`4,410` (`17,640 B`)** | **`+44` (`+176 B`)** | After fixing `libcpmt` range: **`+34` (`+136 B`)** |

### 4.2 `.text$x` Size Breakdown

| Metric | GOG | Ours | Diff |
|---|---:|---:|---:|
| **`.text$x` total** (`0x00A6E9A0..0x00ACE0C0`) | `390,944 B` | `392,919 B` | **`+1,975 B`** |
| — Phantom `libcpmt` (`cerr.obj` `127 B` + `ushcerr.obj` `275 B`) | `0 B` | `402 B` | **`+402 B`** |
| — Real `libcpmt` (`196 B`) + `libcmt` (`41 B`) + `nxustream2` (`6,947 B`) + `tinyxml` (`921 B`) + `engine` (`384,412 B`) | `390,944 B` | `392,517 B` | **`+1,573 B`** |

*(The earlier `-32 B` / 8-handler `.rdata$sxdata` and `-153 B` `.text$x` deltas seen in intermediate checks reflect the same two buckets: a few third-party handlers folded via `/OPT:ICF` between `tinyxml` and `nxustream2` (`-4` handlers = `-16 B`), plus minor EH-state/unwind-funclet diffs in engine COMDATs and nonmatching functions, while the current wave's net total is `+44` handlers / `+1,975 B` due to `+10` phantom `libcpmt` handlers and `+38` extra engine EH handlers.)*

---

## 5. Actionable Recommendations (Ordered by Impact)

1. **Fix `RANGES["libcpmt"]` in `tools/link/libmembers.py` (HIGH IMPACT, 1-line fix):**
   - Change `"libcpmt": (0x0089B990, 0x008E0DCB)` to **`"libcpmt": (0x008DFD0C, 0x008E0DCB)`** and require `by_name=True` (or forbid `.CRT$XCC` objects unless `by_name=True`) for `libcpmt`.
   - **Immediate savings:** `-8,006 B` `.text`, `-402 B` `.text$x`, `-196 B` `.text$yc`, `-70 B` `.text$yd`, `-32 B` `.CRT$XCC`, `-1,032 B` `.rdata`/`.rdata$r`, `-860 B` `.data`, `-436 B` `.bss`, **`-10` SafeSEH handlers (`-40 B`)**.
2. **Allow relocations at offset `< 3` in `tools/link/libmembers.py`:**
   - Replace the 3-byte prefix index skip (`if any(o < 3 for o in roffs): continue`) with a fallback scan (e.g., matching the first 3 contiguous non-relocated bytes, or matching by masked length + padding).
   - **Immediate impact:** Correctly orders **30 exact-matching `NxuStream2` functions (`1,648 B`)** (including `NXU::fstring`, `NXU::SaveCollada::fstring`) plus late/CRT functions (`secchk`, `gs_report`, etc.) back into their exact GOG positions.
3. **Add GOG's late post-middleware pass `0x00A6E230..0x00A6E990` as a second allowed range for `zlib` and `libcmt` in `libmembers.py`:**
   - Places `zlib:zutil.obj` (`0x00A6E230`) and the late `libcmt` objects (`setjmp3`, `longjmp`, `towupper`, `87ctran`, `exp_pentium4`, `strspn`) at their exact GOG end-of-`.text` positions.
4. **Drop unused `NXU_ScaledCopy.obj` and `NXU_GraphicsMesh.obj` from `libobjs/nxustream2/` placement:**
   - Require ≥ 2 matched sections or `by_name=True` before placing an archive member so 1-stub false matches don't pull `NXU_GraphicsMesh.obj`'s `44 B` `.rdata`.
5. **(Optional, for final 100% `NxuStream2` byte parity — 5 functions, `1,824 B`):**
   - Apply BioWare's 3-function patch in `tools/third_party/build_nxustream.py` (to a temp copy of `NXU_tinyxmlparser.cpp`, never editing the SDK): `name->reserve(32)` in `ReadName`, `text->reserve(32)` in `ReadText`, and `static TiXmlString` + `"</" + value + ">"` in `TiXmlElement::Parse`. That restores all 5 remaining `NxuStream2` functions (`1,504 B` + `320 B` `NXU_tinystr::operator+`) to 100% parity (`1,042 / 1,042`).
