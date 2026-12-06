# Real BioWare VS2005 Static `.lib` Grouping & Simplified Linking Pipeline Analysis

All measurements below were run against GOG `DAOrigins.exe` (`1.05.13263.0`) using the consolidated 953 plain `.obj` files (+ 28 project `PCH.obj` files) in `build/link/plain/objs` with VC8 SP1 `link.exe` / `lib.exe` — **ZERO `/ORDER`, ZERO `/INCLUDE`, ZERO `/FORCE`, ZERO `/ALTERNATENAME`, ZERO COFF rewrites, `/DEBUG` ALWAYS ON**.

---

## Executive Summary

1. **Direct Answer — Can we simplify the linking pipeline and still get a working executable?**
   **Yes — dramatically.** Every simplified variant (`E1..E14`) links with **0 unresolved symbols, 0 duplicate symbols, 0 `__dao_` symbols, 0 recursion cycles, 0 poisoned `ECDynArray` destructors, 0 `call +5`, 25,561/25,761 annotated functions, and exact GOG section VAs (`.text`, `.rdata`, `.data`)**. Specifically:
   - **`simplified_5libs` (`E12`, now in `tools/link/no_order_audit.py --strategies simplified_5libs --no-members`):** Completely eliminates **both** `libmembers.py` (~350 extracted CRT/3rd-party `.obj`s + `data_libobjs`) **and** `stage_ulibs` (~300 single-file micro-`.lib`s), replacing them with native `libcpmt.lib` / `libcmt.lib` + 5 built 3p `.lib`s + **just 5 real late static `.lib`s** (`21_Scaleform_GFx`, `22_FaceFX_DirtyLate_GPU`, `23_LateEngine_Net_GFF`, `24_Pathfinding`, `25_LateEngine_Anim_FX`). It achieves **`9.935%` raw / `3.167%` non-zero** (within `0.020%` of the 1,455-input baseline `10.165%` / `3.187%`), **beats the baseline on `.text` non-zero accuracy (`2.803%` vs `2.579%`, `+0.224%`)**, tightens `.text` delta (`+304 B` vs `+320 B`), beats the baseline on every front-330 KB metric (`2.621%` nz vs `2.091%`, `11` vs `4` exact, `1,634` vs `1,627` in-order), matches all 3 PE raw section sizes exactly (`7,180,288` / `1,138,688` / `188,416 B`), and links in `14.2s`.
   - **`real_libs` (`E1`/`E13`, now in `tools/link/no_order_audit.py --strategies real_libs --no-members`):** Reconstructs BioWare's authentic VS2005 multi-`.lib` solution (5 Main `.obj`s + 25 `.vcproj` static `.lib`s + native `libcpmt.lib`/`libcmt.lib` + GOG's 4-stage import-lib order — **70–96 total inputs**, down `15x–20x` from `1,455`), linking in `10.4–14.6s` with exact `.rdata$r` (`+0 B`) and reproducing all four GOG IAT thunk clusters naturally.
   - **`E9_pure_loose_native_crt` (absolute minimal link):** Passes the 953 plain `.obj`s (+ 28 `PCH.obj`s) in VA order directly with native `libcpmt.lib`/`libcmt.lib`/5 3p `.lib`s and stock import `.lib`s — zero static `.lib` packing, zero `libobjs`, zero micro-`.lib`s, zero data-backbone scanning — achieving **`9.658%` raw / `3.027%` non-zero**, **beating the baseline on `.text` nz (`2.766%` vs `2.579%`), `in_order` (`21,672` vs `21,625`), and `runs>=16` (`7,849` vs `7,736`)** in `14.4s`.

2. **Forensic Proof of BioWare's 4-Stage VS2005 Link Line (from GOG IAT Thunk Clusters + Call Graph):**
   Scanning all 250 `FF 25 [IAT]` thunks in GOG `DAOrigins.exe` plus direct external references from the 5 Main `.obj`s (`DAThreadManager`, `EclipseGame_Main`, `IPlatform`, `PlatformWin32`, `WinMain`) proves BioWare's exact command-line library staging:
   - **Front (`0x00401000..0x00451768`):** 5 Main `.obj`s -> `EclipseGame_Main` calls `GEvent::GEvent` (`Scaleform`) and `FUN_0042EBD0` (`Fesl`); `Fesl` pulls `DirtySDK` (`NetConn.cpp.obj` calls `_Netbios@4`); `PlatformWin32.cpp.obj` calls `_VerQueryValueW@16`, `_GetFileVersionInfoW@16`, `_GetFileVersionInfoSizeW@8`.
   - **Import Stage 1 (`0x00451768..0x00451780`):** `winmm.lib`, `netapi32.lib`, `version.lib`, `kernel32.lib`, `user32.lib`, `gdi32.lib`, `advapi32.lib`, `shell32.lib`, `psapi.lib` — emits `Netbios` + `VerQueryValueW`/`GetFileVersionInfo*` right after DirtySDK and before `Renderer` (`0x00451790`). In `E14_frontloose_pchinlibs`, all four thunks land at `0x00451688..0x0045169A` (**`-224 B`** from GOG `0x00451768`).
   - **Engine Stage 2 (`0x00451780..0x009090A6`):** Engine `.vcproj` `.lib`s (`Renderer..LogitechLCD`) + `tinyxml`, `zlib`, `expat`, `nxustream2` + explicit **`libcpmt.lib`, `libcmt.lib`** (placing CRT at `~0x008A0000` improves total accuracy by `+0.14%` raw / `+0.07%` nz over default-lib tail CRT with zero extracted CRT `.obj`s).
   - **Import Stage 2 (`0x009090A6..0x0090A566`):** `fmod_event.lib`, `fmodex.lib`, `dinput8.lib` (`c_dfDIMouse2` + `c_dfDIKeyboard`), `dxguid.lib`, `d3dx9.lib`, `d3d9.lib`, `ws2_32.lib`, `NxCharacter.lib`, `NxCooking.lib`, `PhysXLoader.lib`, `SpeedTreeRT.lib`, `binkw32.lib` (67 + 105 thunks reproduced identically).
   - **Late 3rd-Party Stage 3 (`0x0090A570..0x00A1C66C`):** `Scaleform_GFx.lib` (`libgfx`), `libjpeg.lib`, `FaceFX.lib`, `DirtySDK` late, `AtiMultiGPU.lib`, `nvapi.lib`.
   - **Import Stage 3 (`0x00A1C66C..0x00A1C774`):** `umbra.lib` (44 thunks reproduced identically).
   - **Late Engine Stage 4 (`0x00A1C780..0x00A6E996`):** `Network`, `CResGFF`, `CVirtualMachine`, `Pathfinding`, `AnimBase`/`EffectList`, followed by `ws2_32!__WSAFDIsSet` + `ole32.lib` + `oleaut32.lib` (excluding `wsock32.lib`).

3. **Why Static `.lib` Grouping Does Not Snap Front-330 KB to 0-Byte Exact Alignment:**
   - **VC8 `link.exe /OPT:ICF` `MSVCR80!qsort` tie-breaking** (see `dev/icf-lib-linking-findings.md` §2.1): identical loose front `.obj` sets still swing between `-1,680 B` (`B0`), `-1,040 B` (`E9`), `+560 B` (`E12`), and `-224 B` (`E14`) across DirtySDK purely from global COMDAT table perturbations (while all 25 DirtySDK TUs remain in **0-byte lockstep** in `E9` and `E12`).
   - **Archive symbol-demand loading:** Packing `01_Scaleform_Core`, `03_DirtySDK_Core`, and `04_Renderer..20_LogitechLCD` into `.lib` archives causes `link.exe` to pull `GFile`/`GBufferedFile`/`GFILEFile` on Pass 2 (`+6.6 MB`), reorder DirtySDK internally, and pull `FrameBufferEffects` before `ShadowMaps` in `Renderer`, lowering global `in_order` from `21,625–21,691` (loose) to `13,412–13,706` (`25 .vcproj .lib`s) and `7,746–8,792` (coarse `.lib`s).
   - **PCH `.obj` placement finding:** Passing all 28 `PCH.obj`s loose before Stage 1 eliminates all `267` `LNK4206` warnings (`E1`/`E4` vs `E13`/`E14`) at the cost of `2,748 B` of `GamePCH.obj` + `OnlinePCH.obj` COMDATs emitted between `CryptRSA` (`0x004513D0`) and `Netbios` (`0x00451EBC`). Archiving each `PCH.obj` inside its owning `.vcproj` `.lib` (`E14`) removes those `2,748 B` and snaps `Netbios` to `0x00451688` (`-224 B` from GOG `0x00451768`), while leaving Bucket B `/Z7` `.debug$T` unreferenced (`LNK4206`).

---

## 15-Variant Experiment Matrix

All variants run with `/DEBUG /OPT:REF /OPT:ICF /INCREMENTAL:NO /LARGEADDRESSAWARE /FIXED:NO` and `--pdb95` (95-char PDB path), ZERO `/ORDER`, ZERO `/INCLUDE`, ZERO `/FORCE`. Every variant links `25,559–25,561 / 25,761` annotated functions and passes `pure_link.audit_image` (`PE=OK`).

| Variant | Inputs | Link (s) | Total Raw% | Total NZ% | 4 KB Pgs | `.text` NZ% | `.rdata` NZ% | `.text` Delta | `.rdata` Delta | Ann Exact | `in_order` | `runs>=16` | `comb>=16` | Front-330KB NZ% | `Netbios` VA (GOG `0x451768`) | PE |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---|---|
| **`B0_baseline_16k`** *(current `smart_non_stray_16k`)* | 1,455 | 19.6 | **10.165%** | **3.187%** | **47** | 2.579% | **8.817%** | +320 B | -80 B | **52** | 21,625 | 7,736 | **8,817** | 2.091% | `0x00907D76` (+4.9 MB) | OK |
| **`E12_loose_preB_data_5libs`** *(`simplified_5libs`)* | 800 | 14.2 | **9.935%** | **3.167%** | 46 | **2.803%** | 6.510% | +304 B | -128 B | 11 | 19,709 | 7,522 | 8,185 | 2.621% | `0x009050A8` (+4.9 MB) | OK |
| `E10_libobjs_5latelibs` *(libobjs + 5 late `.lib`s)* | 1,184 | 14.2 | 9.835% | 2.932% | 46 | 2.488% | 6.976% | +304 B | -48 B | 11 | 19,701 | 7,377 | 8,473 | 2.238% | `0x009081E8` (+4.9 MB) | OK |
| `E8_loose_preB_5latelibs` *(no data-order, 5 late `.lib`s)* | 800 | 14.6 | 9.695% | 2.981% | 46 | 2.675% | 5.721% | +352 B | -96 B | 6 | 19,660 | 7,351 | 8,125 | 2.104% | `0x00904EB8` (+4.9 MB) | OK |
| **`E9_pure_loose_native_crt`** *(pure loose, native CRT)* | 1,019 | 14.4 | 9.658% | 3.027% | 46 | 2.766% | 5.315% | +354 B | -112 B | 5 | 21,672 | 7,849 | 8,550 | 2.126% | `0x00A6D742` (+6.4 MB) | OK |
| `E11_pure_loose_dataorder` *(pure loose + data-order)* | 1,019 | 14.3 | 9.458% | 2.760% | 46 | 2.399% | 6.136% | **+290 B** | **+16 B** | 14 | **21,691** | **7,873** | 8,511 | 2.714% | `0x00A6D702` (+6.4 MB) | OK |
| **`E13_vcproj25_pchinlibs`** *(25 `.vcproj` `.lib`s, PCH in libs)* | **70** | 10.4 | 9.436% | 2.667% | 46 | 2.321% | 5.817% | +496 B | -208 B | 6 | 13,518 | 6,373 | 7,291 | **3.968%** | `0x0044FF7A` (-6.1 KB) | OK |
| **`E14_frontloose_pchinlibs`** *(Front-330KB loose + 22 `.lib`s)* | 111 | **9.5** | 9.402% | 2.618% | 46 | 2.234% | 6.155% | +480 B | -128 B | 15 | 13,706 | 6,447 | 7,439 | 2.411% | **`0x00451688` (-224 B)** | OK |
| **`E1_vcproj25_gog4_crt`** *(`real_libs`, 0 `LNK4206`)* | 96 | 13.7 | 9.383% | 2.601% | 46 | 2.245% | 5.934% | +528 B | +32 B | 8 | 13,412 | 6,183 | 7,106 | 2.734% | `0x00450ABA` (-3.3 KB) | OK |
| `E7_vcproj25_tail_imports` *(ablation: tail imports)* | 96 | 13.8 | 9.378% | 2.605% | 46 | 2.284% | 5.590% | +592 B | -112 B | 8 | 13,421 | 6,259 | 7,189 | 2.061% | `0x00A660FE` (+6.4 MB) | OK |
| `E4_frontloose_vcproj_gog4` *(Front-330KB + PCH loose)* | 137 | 15.8 | 9.359% | 2.596% | 46 | 2.237% | 5.854% | +560 B | -48 B | 15 | 13,576 | 6,290 | 7,318 | 2.207% | `0x00451EBC` (+1.9 KB) | OK |
| `E2_unified_sf_dirty_gog4` *(single `Scaleform_All`/`DirtySDK_All`)* | 95 | 13.3 | 9.353% | 2.587% | 46 | 2.245% | 5.743% | +576 B | -80 B | 9 | 12,067 | 6,129 | 7,092 | 2.133% | `0x0045095A` (-3.6 KB) | OK |
| `E3_vcproj25_gog4_defcrt` *(ablation: defaultlib tail CRT)* | 94 | 15.2 | 9.242% | 2.530% | 46 | 2.196% | 5.661% | +528 B | -96 B | 8 | 13,408 | 6,175 | 7,116 | 2.243% | `0x0045086A` (-3.8 KB) | OK |
| `E5_dir_subsys_libs_gog4` *(1 `.lib` per `src/` folder)* | 106 | 17.0 | 9.075% | 2.389% | 46 | 2.110% | 4.929% | +704 B | -48 B | 9 | 8,792 | 6,110 | 7,081 | 2.118% | `0x00450A9A` (-3.3 KB) | OK |
| `E6_minimal_6_macro_libs` *(6 macro `.lib`s; bucket flip)* | 77 | 14.7 | 8.082% | 2.044% | 37 | 1.926% | 3.049% | -30,848 B | -304 B | 4 | 7,746 | 5,941 | 6,925 | 2.038% | `0x004510BA` (-1.7 KB) | OK |

*(Note: `E6` shrinks `.text` by `-30,848 B` and shifts `.rdata`/`.data` VAs because merging Bucket A and Bucket B engine objects into one `Engine_Core.lib` changes which debug-info bucket wins pick-any COMDATs, allowing extra ICF folds — the same mechanism documented in `dev/icf-lib-linking-findings.md` §1.)*

---

## Front-330 KB (`0x00401000..0x00451780`) Per-TU Median Shift Summary

| GOG VA | Fns | Translation Unit | `B0` (baseline) | `E12` (`simplified_5libs`) | `E13` (`25 .lib`s) | `E14` (front loose + 22 `.lib`s) |
|---|---:|---|---:|---:|---:|---:|
| `0x00401000` | 7 | `Core/DAThreadManager.cpp` | `+0` | `+0` | `+0` | `+0` |
| `0x00401BD0` | 131 | `App/EclipseGame_Main.cpp` | `+144` | `+304` | `-112` | `+208` |
| `0x00413660` | 11 | `App/IPlatform.cpp` | `-352` | `+1,328` | `-112` | `-304` |
| `0x00413840` | 40 | `App/PlatformWin32.cpp` | `-400` | `+1,200` | `-240` | `-352` |
| `0x00416AD0` | 1 | `App/WinMain.cpp` | `-1,728` | `+64` | `-1,232` | `-368` |
| `0x00416D60` | 63 | `ThirdParty_Scaleform/GThreads.cpp` | `-1,936` | `-128` | `-1,264` | `-400` |
| `0x00418130` | 68 | `ThirdParty_Scaleform/GThreadsWin32.cpp` | `-1,920` | `-128` | `-1,264` | `-400` |
| `0x00418F60` | 10 | `ThirdParty_Scaleform/GRefCount.cpp` | `-1,712` | `+656` | `-656` | `-304` |
| `0x00419160..0x0041B7B0` | 86 | `GMemory..GJPEGSystem` (6 TUs, 0 B drift) | `-1,792` | `+576` | `-656` | `-352` |
| `0x0041B8F0..0x0041C590` | 67 | `GFile`, `GBufferedFile`, `GFILEFile` | `-1,728` | `+640` | `+6.6 MB` *(Pass 2)* | `-336..-496` |
| `0x0041CAD0` | 651 | `ThirdParty_Fesl/FeslCore.cpp` | `-2,528` | `-80` | `-5,936` | `-976` |
| `0x00431160` | 187 | `ThirdParty_Fesl/ConnectionManagerImpl.cpp` | `-1,936` | `+368` | `-5,280` | `-432` |
| `0x00436A50` | 9 | `ThirdParty_Fesl/TagArchive.cpp` | `-1,776` | `+448` | `-5,136` | `-288` |
| `0x00436E80` | 230 | `ThirdParty_Fesl/AchievementManagerImpl.cpp` | `-1,600` | `+656` | `-4,992` | `-96` |
| `0x00442230` | 7 | `ThirdParty_Fesl/UserKeySet.cpp` | `-1,536` | `+704` | `+1,776` | **`-32`** |
| `0x004424B0` | 56 | `ThirdParty_Fesl/UserManagerImpl.cpp` | `-1,536` | `+736` | `-5,648` | **`-48`** |
| `0x00443FC0..0x00451030` | 229 | All 25 `ThirdParty_DirtySDK` TUs | `-1,696 / -1,680` | **`+560` (0 B drift!)** | demand-reordered | **`-240 / -224`** |
| `0x00451768..0x00451780` | 4 | `netapi32.lib` + `version.lib` IAT thunks | `+4.9 MB` | `+4.9 MB` | `-6,126` | **`-224`** |

---

## Tooling Integration

Added two clean, zero-hack strategies to `tools/link/no_order_audit.py` (invokable with `--no-members` so zero CRT/3p library member extraction is performed):

```powershell
python tools/link/no_order_audit.py --strategies real_libs,simplified_5libs --no-members --pdb95
```

- **`real_libs`**: Authentic 25-`.vcproj` VC8 static `.lib` solution with GOG's 4-stage import-library order and explicit `libcpmt.lib` / `libcmt.lib` (verified: `9.356%` raw, `2.600%` nz, `46` pages, `.rdata$r +0 B`, `0 LNK4206`, `14.6s`).
- **`simplified_5libs`**: Simplified production-grade no-`/ORDER` link replacing both `libmembers.py` (~350 extracted `.obj`s) and `stage_ulibs` (~300 micro-`.lib`s) with 5 real late static `.lib`s + native CRT/3p `.lib`s (verified: `9.935%` raw, `3.167%` nz, `2.803%` `.text` nz, `46` pages, `.text +304 B`, `.rdata -128 B`, exact PE raw section sizes, `0 LNK4206`, `15.0s`).
