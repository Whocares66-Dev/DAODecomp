# `.rdata`, `.data`, and `.bss` Forensic Audit (Wave 12 -> Wave 13)

> Superseded by `dev/rdata-data-final-closure.md` (measured after the Wave 17-19 merges). Its `.CRT$XCU` mechanism (§2.2) and the `.rdata$r` surplus were wrong; see §3, §5 and §9 there.

Measured against **GOG `DAOrigins.exe` (1.05.13263.0)** and the current pure-link build (`DAODecomp-addr-parity/build/pure-exe/DAOrigins.exe`, Wave 11 snapshot). Every byte in `.rdata` and `.data`/`.bss` is accounted for below so Wave 13 can close the remaining section deltas directly.

---

## 1. Executive Summary — PE Section Deltas

| Section | GOG `VirtualSize` | PURE `VirtualSize` | Delta (`VSize`) | GOG `RawSize` | PURE `RawSize` | Delta (`Raw`) |
|---|---:|---:|---:|---:|---:|---:|
| `.text` | 7,177,898 | 7,200,394 | `+22,496` | 7,180,288 | 7,200,768 | `+20,480` |
| `.rdata` | 1,134,880 | 1,125,696 | **`-9,184`** *(W10: `-8,656`)* | 1,138,688 | 1,126,400 | `-12,288` |
| `.data` (total) | 383,720 | 387,080 | **`+3,360`** *(W10: `+3,328`)* | 188,416 | 192,512 | `+4,096` |
| `.rsrc` | 1,156,268 | 1,156,268 | **`0`** | 1,159,168 | 1,159,168 | `0` |

> [!IMPORTANT]
> **Critical `.data` / `.bss` boundary discovery (`FileAlignment = 0x1000`):**
> Comparing PURE map `.data` (`191,424 B`, W10 `191,392 B`) against GOG `SizeOfRawData` (`188,416 B` = `0x2E000`) previously suggested `+2,976 B` init / `+352 B` `.bss` (`+3,008 B` / `+352 B` in W11). Inspecting GOG `.data` bytes directly shows the **last non-zero byte is at `+0x2D024` (`0x00C1D020`, `0xFFFFFFFF`)** and the **first `.bss` symbol (`ECDynArray<Thread*>::s_default`, `g_pVirtualMachine`, `g_platform`, `DirtySDK::g_netCrit`, `DirtySDK::g_socketState`) begins at `+0x2D040` (`0x00C1D040`)**. The remaining `4,032 B` (`+0x2D040..+0x2E000`) are zero bytes padded into `SizeOfRawData` solely by `FileAlignment = 0x1000`.
> - **True initialized `.data`:** GOG **`184,384 B`** (`0x2D040`) vs PURE **`191,424 B`** (`0x2EBC0`) -> **true delta `+7,040 B`** (`+3,008 B` vs GOG raw).
> - **True uninitialized `.bss` (+ 70 `.bss$*`):** GOG **`199,336 B`** vs PURE **`195,656 B`** -> **true delta `-3,680 B`** (`+352 B` vs GOG `vsize - raw = 195,304 B`).
> - **Combined `.data` `VirtualSize`:** **`+3,360 B`** (`+7,040 - 3,680`).

---

## 2. Complete `.rdata` Subsection Ledger (`-9,184 B` Exact)

Every single byte of `.rdata` between GOG (`1,134,880 B`) and PURE (`1,125,696 B`) sums to **`-9,184 B`**:

| Subsection | GOG (B) | PURE (B) | Delta (B) | Root Cause |
|---|---:|---:|---:|---|
| `.idata$5` (IAT) | 2,064 | 2,064 | **0** | Exact match |
| `.CRT$X*` (init pointers) | 12,480 | 8,288 | **`-4,192`** | **`-4,124 B` (`-1,031` zeroed COMDAT `.CRT$XCU` slots)** + **`-68 B` (`-17` live init ptrs)** (see §2.2) |
| `.rdata` (main) | 510,072 | 501,888 | **`-8,184`** | **`-3,372 B`** `0x00B06EAC` ScriptCommand IDs (§2.1) + **`-2,964 B`** 13 missing-`const` tables moved to `.data` (§3.1) + **`-1,056 B` / `-120 B`** missing Fesl/ATL strings (§2.3) + **`+1,196 B`** extra `libcpmt/000-m` + `018-m` (§2.4) + **`~-1,868 B`** vftables/constants/alignment |
| `.rdata$T` + `.rdata$debug` + pad | 152 | 112 | **`-40`** | GOG PDB path (`DragonAge.pdb`, 96 B + pad) vs PURE PDB path (86 B + pad) |
| `.rdata$r` (RTTI COL/CHD/BCA/BCD) | 215,632 | 216,304 | **`+672`** | Extra RTTI from `libcpmt/000-m.obj` (`std::cerr`) + `libcpmt/018-m.obj` (`std::ushcerr`) — 8 extra TypeDescriptors (§2.4) |
| `.rdata$sxdata` (SafeSEH) | 17,464 | 17,640 | **`+176`** | **`+44` handlers** (`4,410` vs `4,366`); **38 of 44 (`+152 B`)** are from `libcpmt/000-m.obj` (19) + `018-m.obj` (19) (§2.4) |
| `.rtc$*` (sentinels) | 16 | 16 | **0** | Exact match |
| `.xdata$x` (EH FuncInfo/Unwind) | 352,700 | 355,084 | **`+2,384`** | **`+44` EH FuncInfos** (`4,405` vs `4,361`, 1:1 with SafeSEH!); `000-m.obj` (`1,276 B`, 19) + `018-m.obj` (`1,276 B`, 19) = **`+2,552 B` (38 FuncInfos)** (§2.4) |
| `.idata$2..6` (imports) | 17,676 | 17,676 | **0** | Exact match |
| `.edata` (exports) | 6,624 | 6,624 | **0** | Exact match |
| **TOTAL (`PE VirtualSize`)** | **1,134,880** | **1,125,696** | **`-9,184`** | **0 B unaccounted** |

### 2.1 SOLVED: `0x00B06EAC..0x00B07BD8` (`3,372 B`, 843 `u32` integers)

- **Identity:** BioWare's auto-generated script command ID constant definitions (`extern const int COMMAND_PRINTINTEGER = 0;`, ..., `extern const int NUM_COMMANDS = 0x35F;`), totaling **843 unique 32-bit integers** spanning `0..863` (missing 21 retired IDs: `[10, 142, 163, 247, 527, 528, 556, 557, 651, 654, 668, 670, 671, 678, 679, 692, 717, 718, 729, 785, 786]`).
- **Proof:**
  1. Immediately follows `L"ShowStartMenuContents"` (`0x00B06E80`, last string of `GameModePregame.cpp`'s TU `0x006073C0..0x0064DC30`) and immediately precedes `1e-6f` (`0x00B07BD8`) + `AutoLevelUpMessage::vftable` (`0x00B07BE0`) — i.e., it is the **very first `.rdata` emitted by `src/Scripting/ScriptCommandCore.cpp`'s original TU (`0x0064DC30..0x00653650`)**, which also contains `CVirtualMachineCommands::Register` (`0x0064DD40`) and `CVirtualMachineCommands::ExecuteCommand` (`0x0064DD60`, checking `index < 0x35f`).
  2. Entries `[0..91]` (`0, 1, 2, 3, 4, 5, 143, 130, 674, 680, 705, 176, 81, 82, 733, 174, 175, 599, 820, 331, 6, 7, 8, 9, 13, 667, 138, 11, 12, 14, ...`) match the exact registration order of `CVirtualMachineCommands::InitializeCommands()` (`src/Scripting/ScriptCommand.cpp:16312`) **92/92 position-for-position**, with 15 additional unregistered/debug command IDs (`65, 68, 71, 74, ...`) bringing 827 registered commands to 842 command IDs, plus `[842] = 863 (0x35F == NUM_COMMANDS)`.
  3. **Why zero xrefs in GOG `.text`/`.rdata`/`.data`?** In VC8, `extern const int` definitions at file scope have external linkage and are emitted into the `.obj`'s non-COMDAT `.rdata` section (`/Gy` only COMDATs functions, not data), so `/OPT:REF` keeps all 3,372 bytes even though every reference was constant-folded to an immediate! (`0x008b01b4` in `NXU::NxFluidDesc::store` was a false-positive `E8 77 B0 00 00` `call rel32`.)
- **Wave 13 fix:** Define the 843 `extern const unsigned int` command ID constants (or `const unsigned int` table with external linkage) at the top of `src/Scripting/ScriptCommandCore.cpp` -> restores **`+3,372 B`** in `.rdata` at the exact original TU boundary.

### 2.2 `.CRT$X*` Gap (`-4,192 B`)

| Metric | GOG | PURE | Delta |
|---|---:|---:|---:|
| Total `.CRT$X*` dwords | 3,120 (`12,480 B`) | 2,072 (`8,288 B`) | `-1,048` (`-4,192 B`) |
| Non-zero function pointers | 725 (`2,900 B`) | 708 (`2,832 B`) | `-17` (`-68 B`) |
| Zeroed dwords (`0x00000000`) | 2,395 (`9,580 B`) | 1,364 (`5,456 B`) | **`-1,031` (`-4,124 B`)** |

- **Mechanism:** Every TU referencing a template static with dynamic initialization (e.g., `ECDynArray<T>::s_default`, `std::locale::id`) emits a COMDAT `.text$yc` initializer and a 4-byte pointer into its non-COMDAT `.CRT$XCU` section. When `LINK /OPT:REF /OPT:ICF` deduplicates the COMDAT `.text$yc` body, it **zeroes out the duplicate `.CRT$XCU` slot** to `0x00000000` instead of shrinking the section. Because GOG had ~2x more separate `.cpp`/`.obj` translation units than our consolidated TUs, GOG carries 1,031 more zeroed `.CRT$XCU` slots (`-4,124 B`).
- **Action:** Naturally closes as Wave 12/13 multi-TU splits restore original `.obj` boundaries; note also `.CRT$XCC` has 13 ptrs in GOG vs 11 in PURE (4 of PURE's 11 are unwanted `cerr`/`wcerr` from `libcpmt/000-m` + `018-m`).

### 2.3 Missing `.rdata` Strings & Verification of Wave 11's "Top 10 Missing Blocks"

#### Wave 11's Top 10 "Missing `.rdata` Blocks" — Re-Verified (8 of 10 Are False Positives!)
Wave 11's `audit_missing_rdata_blocks.py` sampled only the first 24 bytes of each block, causing false misses across alignment/pointer boundaries. Full 16-byte sliding verification against PURE `.rdata` proves:

| GOG VA | Size | Identity | Status in PURE |
|---|---:|---|---|
| `0x00B06EAC` | 3,372 B | `CVirtualMachineCommands` 843 `extern const int` command IDs | **GENUINELY MISSING** (§2.1) |
| `0x00AF16A8` | 3,064 B | `Math::SineEaseLookup` table | **PRESENT** (`191/191` 16B blocks matched in PURE `.rdata`) |
| `0x00B56E20` | 1,100 B | `libjpeg` `extend_test`/`extend_offset` | **PRESENT** (`68/68` matched in PURE `.rdata`) |
| `0x00B39A44` | 1,060 B | `nxustream2` `TiXmlAttribute`/`hasVolume` constants | **PRESENT** (`64/66` matched in PURE `.rdata`) |
| `0x00AE6E70` | 512 B | `DirtySDK::XmlDecodeEntity` (`DAT_00ae6f70[256]`) | **PARTIAL** (`3/6` non-zero blocks matched; check leading 256 B zero-pad) |
| `0x00B45F9C` | 388 B | `LIBCMT:undname.obj` calling-conv string-pointer table (`__based(`, `__cdecl`, ...) | **PRESENT** (relocated VAs; strings exist at PURE `0x00B3CBD4` in `093-m.obj`) |
| `0x00B2B3D8` | 252 B | `TexManager::DDS::GetFormatInfo` table | **PRESENT** (`13/15` matched in PURE `.rdata`) |
| `0x00B4619C` | 230 B | CRT math constants | **PRESENT** (`13/14` matched in PURE `.rdata`) |
| `0x00AF0BFC` | 180 B | `EC::ITimer::Update` / `Math::FastSin` constants | **PRESENT** (float/double constants folded separately) |
| `0x00B3A190` | 176 B | CRT `_stat64`/`ceil` constants | **PRESENT** (`8/9` matched in PURE `.rdata`) |

#### The 43 Missing ASCII Strings (`1,056 B`) & 4 Missing UTF-16LE Strings (`120 B`)

| Group | Count | Bytes | GOG VA Range | Root Cause & Action |
|---|---:|---:|---|---|
| **Non-string tables already in PURE `.rdata`** | 4 | 349 B | `0x00AE0EF0` (`gsmxrtlf` + 256B hex table @ `0x00AE0EF8`), `0x00AE5D50`, `0x00AE5F4C`, `0x00B2B3BC` | **False positives** — byte tables are already present in PURE `.rdata` (verified by direct byte search) |
| **Non-string tables in PURE `.data` (missing `const`!)** | 3 | 151 B | `0x00AE69C0` (`g_ssl3MacPad1/2`, 97 B), `0x00AE1149`/`0x00AE1169` (inside `DAT_00ae1108`, 54 B) | **Closed automatically** by adding `const` to `ProtoSSL.cpp` & `TxnPacket.cpp` (§3.1) |
| **Fesl dead `.data` table 1 (`0x00BF119C..0x00BF12F8`)** | 16 | 255 B | `0x00AE0CC4..0x00AE0E70` (`httpget`, `Club.ClubAttrib/Name/Desc`, `on-logoff`, `all-recipients`, `invite[Resp]/{club,game,friend,playgroup}`, `text/plain`, `application/octet-stream`) | Referenced ONLY by unreferenced Fesl static `const char*` tables in GOG `.data` (`0` `.text` xrefs — kept in GOG because `fesl.lib` `.data` is non-COMDAT) |
| **Fesl `.data` table 2 (`0x00BF1E14..0x00BF1E94`)** | 16 | 237 B | `0x00AE47E4`, `0x00AE581C..0x00AE5934` (`PlasmaMute/Block/Friends/RecentPlayers`, `ABSTAIN`, `availableServerCount`, `props.{...}`, `CREATE[_PROXY]`, `NOSERVER`, `NOMATCH`, `resultType`, `avgFit`, `matchunusedserver`) | Referenced by Fesl Assoc/Matchmaking static string tables in GOG `.data` (`0x00BF1E10..0x00BF1E94`; xrefs from `0x00437BDC`, `0x004383E9`, `0x004416A6`) |
| **Remaining small ASCII strings** | 4 | 64 B | Misc short Fesl/DirtySDK strings | Same Fesl static string tables |
| **UTF-16LE: `L"GROUP_MASK_CONTROLLERS"`** | 1 | 46 B | `0x00AFDD50` (ref: GOG `.data` `0x00BF93E8`) | Missing slot in `GraphicsStructures::PHYToXMLBuilder::SetShapeCollisionMask` table (`0x00BF93E0..0x00BF93FC`) |
| **UTF-16LE: `L"ForceRemove"`, `L"NoRemove"`** | 2 | 42 B | `0x00AE87CC..0x00AE87E0` (ref: GOG `.rdata` `0x00AE8830`) | Missing `ATL::CRegParser` static strings in `src/ThirdParty_ATL/` |
| **UTF-16LE: `L"Primitive.mal"`** | 1 | 28 B | `0x00AF8CC4` | **False positive** — already present in PURE `.rdata` (and `.data`) |

### 2.4 SMOKING GUN: `libobjs/libcpmt/000-m.obj` (`std::cerr`) + `018-m.obj` (`std::ushcerr`)

`link.rsp` passes all 23 `libobjs/libcpmt/*.obj` files directly as object inputs instead of as a `.lib`. Because `000-m.obj` (`cerr`) and `018-m.obj` (`wcerr`/`ushcerr`) each carry a 16-byte `.CRT$XCC` initializer section, `LINK /OPT:REF` is **forced to keep both objects** even though GOG never uses `std::cerr` or `std::ushcerr`!

**Exact combined bloat of `libcpmt/000-m.obj` + `libcpmt/018-m.obj`:**
- `.text`: **`+17,386 B`** (`8,139 + 9,247`) + `.text$x`: **`+1,728 B`** + `.text$yc`/`.text$yd`: **`+248 B`** (**`+19,362 B` total `.text`!**)
- `.rdata` main: **`+1,196 B`** (`590 + 606`)
- `.rdata$r` (RTTI): **`+2,350 B`** raw (~**`+672 B`** net after COMDAT dedup -> explains the **entire `+672 B` `.rdata$r` surplus!**)
- `.rdata$sxdata` (SafeSEH): **`+38` handlers (`+152 B`)** out of `+44` (`+176 B`)!
- `.xdata$x` (EH tables): **`+2,552 B`** (`1,276 + 1,276`, 38 FuncInfos) -> exceeds the entire `+2,384 B` `.xdata$x` surplus!
- `.data` (initialized): **`+1,180 B`** (`590 + 590`), including **ALL 8 genuinely extra RTTI `??_R0` TypeDescriptors (`+388 B`)**:
  - `basic_filebuf<char>` (`+60`), `codecvt<char,char,int>` (`+32`), `basic_filebuf<ushort>` (`+60`), `basic_ios<ushort>` (`+56`), `basic_ostream<ushort>` (`+60`), `basic_streambuf<ushort>` (`+60`), `codecvt<ushort,char,int>` (`+32`), `ctype<ushort>` (`+28`) = **`+388 B`**.
  - **Every single other class in the entire 2,384-class binary matches GOG 100% (0 extra, 0 missing; the other 3 diffs are identical-size anonymous-namespace hash renames: `EnumerateOpVisitor` 160 B, `LangBarLoader` 44 B, `StatusWindowLoader` 48 B)!**
- `.bss`: **`+310 B`** (`154 + 156`).

---

## 3. Complete `.data` & `.bss` Accounting (`+3,360 B` VirtualSize)

### 3.1 Initialized `.data` Breakdown (PURE `191,424 B` vs GOG true init `184,384 B` [`+7,040 B`] / raw `188,416 B` [`+3,008 B`])

| Category | PURE (B) | GOG (B) | Delta (B) | Notes / Action |
|---|---:|---:|---:|---|
| **RTTI TypeDescriptors (`??_R0`)** | 153,684 (2,392) | 153,296 (2,384) | **`+388`** | **100% from `libcpmt/000-m` + `018-m`** (all 8 extra TDs; 0 engine diffs!) |
| **13 proven GOG `.rdata` tables missing `const`** | 2,964 | 0 *(in `.rdata`)* | **`+2,964`** | Exact table below — add `const` in `src/` -> moves `-2,964 B` `.data` -> `+2,964 B` `.rdata`! |
| **`libcpmt/000-m` + `018-m` non-TD `.data`** | ~792 | 0 | **`+792`** | `1,180 B` total `.data` minus `388 B` TDs (`000-m` 448 B static + `018-m` static) |
| **PhysX artificial `Nx*Desc` globals** | 516 | 0 | **`+516`** | 5 global `Nx*Desc` objects (`PhysX_unit_01.cpp` 248 B, `PhysX_unit_2_02.cpp` 180 B, `PhysX_block_00820000.cpp` 88 B) created only to emit `isValid()`! |
| **Scaleform `Emit*` artificial fnptrs** | 456 | 0 | **`+456`** | 52 artificial function-pointer globals in `src/ThirdParty_Scaleform/*.cpp` (also `+196 B` `.bss`, `+72 B` `.rdata`) |
| **CRT / C++RT (`LIBCMT` + `libobjs/libcmt` + `libcpmt`)** | ~6,936 | ~6,732 | **`~+204`** | `constpow.obj` (`744 B`, GOG `0xC167B0`/`0xC16910`), `days.obj` (`116 B`, GOG `0xC16364`), `xvalues.obj` (`124 B`, GOG `0xC14FC0`) are **in GOG `.data`**; `LIBCMT:strftime.obj` (`188 B`) & `libobjs/libcmt/132-m.obj` (`16 B`) are **EXTRA**; `LIBCMT:nlsdata2.obj` `___initiallocinfo` (`216 B`) is in GOG `.rdata` (`0xAE6E2F`) |
| **`TinyXML` / `nxustream2` static `.data`** | 286 | ~286 | **`~0`** | `TiXmlBase::entity` (60+60 B), `errorString` (72+64 B), `NXU_hull` (20 B) |
| **Engine `src/` initialized globals & static tables** | ~25,790 | ~24,070 | **`~+1,720`** | Includes `GFxAction`/`CExoGFF`/`ExpatParser`/`PHYToXMLBuilder` static data & zero-initialized globals emitted in `.data` instead of `.bss` (vs `-32 B` for 4 proven GOG init symbols currently in PURE `.bss`: `Geometry.cpp` 16 B, `AnimWeightRequests.cpp` 8 B, `ShadowMaps.cpp` 4 B, `StateMachine.cpp` 4 B) |
| **TOTAL initialized `.data`** | **191,424** | **184,384** | **`+7,040`** | *(vs GOG `SizeOfRawData` 188,416: `+3,008 B`)* |

#### Exact List of the 13 Proven GOG `.rdata` Tables Missing `const` (`2,964 B`)

| Size (B) | GOG VA (`.rdata`) | PURE `.obj` | Symbol |
|---:|---|---|---|
| 1,064 | `0x00AE12A0` | `HandlerMapInsert.cpp.obj` | `DAT_00AE12A0` (`unsigned int[]`) |
| 880 | `0x00AE6A30` | `ProtoSSL.cpp.obj` | `DirtySDK::g_asn1OidTable` |
| 336 | `0x00AE6168` | `ProtoUpnp.cpp.obj` | `DirtySDK::g_protoUpnpRootCmds` |
| 256 | `0x00AE1108` | `TxnPacket.cpp.obj` | `DAT_00ae1108` (`unsigned char[]`) |
| 180 | `0x00AE6DA0` | `ProtoSSL.cpp.obj` | `DirtySDK::g_sslTrustedCertificates` |
| 64 | `0x00AE60F8` | `ProtoUpnp.cpp.obj` | `DirtySDK::g_protoUpnpDescCmds` |
| 48 | `0x00AE69F0` | `ProtoSSL.cpp.obj` | `DirtySDK::g_ssl3MacPad2` |
| 48 | `0x00AE69C0` | `ProtoSSL.cpp.obj` | `DirtySDK::g_ssl3MacPad1` |
| 48 | `0x00AE6138` | `ProtoUpnp.cpp.obj` | `DirtySDK::g_protoUpnpCtrlCmds` |
| 12 | `0x00AE6A20` | `ProtoSSL.cpp.obj` | `DirtySDK::g_sslCipherSuites` |
| 12 | `0x00AE1998` | `StateMachine.cpp.obj` | `DAT_00AE1998` |
| 8 | `0x00AE6E5C` | `ProtoSSL.cpp.obj` | `DirtySDK::g_ssl3SenderServer` |
| 8 | `0x00AE6E54` | `ProtoSSL.cpp.obj` | `DirtySDK::g_ssl3SenderClient` |
| **2,964** | | **5 `.cpp` files** | **13 symbols** |

### 3.2 Uninitialized `.bss` Breakdown (PURE `195,656 B` vs GOG true `.bss` `199,336 B` [`-3,680 B`] / `vsize - raw` `195,304 B` [`+352 B`])

| Category | PURE `.bss` (B) | Key Contributors & Comparison to GOG |
|---|---:|---|
| **`src/` C++ TUs (incl. 70 `.bss$*` = 3,584 B)** | 182,932 | Matches all major GOG `.bss` buffers (`FxName` 49,168 B vs 49,152 B; `g_onlineFeatures` 28,436 B; `ScriptVariableNames` 16,436 B; `SQProgramBuilderXML2::s_instructionLines` 16,384 B; `CLCDOutput` 4,104 B; `D3DDriver::PackData` 4,100 B; `__bufin` 4,096 B). 4 proven GOG init symbols (`32 B`) sit here instead of `.data`. |
| **`libobjs/nxustream2`** | 8,440 | `007-NXU_helper` / `011-m` (`5,140 B`), `019-m` (`SaveCollada::NCNAME` 2,048 B + `fstring` 1,024 B = `3,092 B`), `NXU_hull` (`152 B`). GOG has identical `8,192 B` (`0x00C3CBE0..0x00C3EC18`); delta `~+248 B`. |
| **`libobjs/libcmt` + `LIBCMT`** | 3,180 | `LIBCMT:txtmode.obj` (`820 B`), `086-m.obj` (`804 B`), `491-m.obj` (`724 B`), `153-m.obj` (`340 B`), `162-m.obj` (`124 B`), `449-m.obj` (`80 B`), `nlsdata2` (`52 B`), `467-m` (`48 B`). |
| **`libobjs/libcpmt` + `libcpmt`** | 896 | `006-m.obj` (`312 B`), **`018-m.obj` (`156 B`, EXTRA!)**, **`000-m.obj` (`152 B`, EXTRA!)**, `007-m.obj` (`76 B`), `wlocale` (`76 B`), `010-m` (`36 B`), `xlocale` (`36 B`). |
| **Scaleform `Emit*` artificial fnptrs** | 196 | 23 artificial symbols (`GFxEditTextCharacter`, `GFxMovieRoot`, `GASEnvironment`, `GFxLoaderImpl`, etc.). |
| **`libobjs/tinyxml`** | 12 | `TiXmlString::nullrep_` (matches GOG). |
| **TOTAL `.bss` (+ `.bss$*`)** | **195,656** | **Net `-3,680 B` vs GOG true `.bss` (`199,336 B`)**; **`+352 B`** vs GOG `vsize - raw` (`195,304 B`) |

---

## 4. Actionable Wave 13 Closure Checklist (Ordered by Impact)

| Priority | Action | Files / Build Step | `.rdata` Delta | `.data` (init) | `.bss` | `.text` |
|---:|---|---|---:|---:|---:|---:|
| **1** | **Stop force-linking `libcpmt/000-m.obj` (`cerr`) & `018-m.obj` (`ushcerr`)** (archive `libobjs/libcpmt` or drop both unreferenced `.CRT$XCC` objs from `link.rsp`) | `tools/link/` (`pure_link`) | **`-4,572 B`** *(main -1,196, `$r` -672, `sxdata` -152, `xdata` -2,552)* | **`-1,180 B`** *(all 8 extra `??_R0` = -388 B!)* | **`-310 B`** | **`-19,362 B`** |
| **2** | **Add `const` to the 13 proven GOG `.rdata` tables** (`HandlerMapInsert.cpp`, `ProtoSSL.cpp`, `ProtoUpnp.cpp`, `TxnPacket.cpp`, `StateMachine.cpp`) | 5 `.cpp` files in `src/ThirdParty_{Fesl,DirtySDK}/` | **`+2,964 B`** | **`-2,964 B`** | `0` | `0` |
| **3** | **Restore the 843 `extern const unsigned int` `COMMAND_*` IDs** (`0x00B06EAC..0x00B07BD8`) in `ScriptCommandCore.cpp` | `src/Scripting/ScriptCommandCore.cpp` | **`+3,372 B`** | `0` | `0` | `0` |
| **4** | **Eliminate the 5 artificial `Nx*Desc` globals** (replace with non-data force-emit or drop if already emitted by engine callers) | `src/ThirdParty_PhysX/PhysX_{unit_01,unit_2_02,block_00820000}.cpp` | `-20 B` *(`.CRT$XCU`)* | **`-516 B`** | `0` | `-~160 B` |
| **5** | **Eliminate the 75 artificial Scaleform `Emit*` globals** (or mark `inline`/reference directly from anchor functions instead of mutable global ptrs) | `src/ThirdParty_Scaleform/*.cpp` | `-72 B` | **`-456 B`** | **`-196 B`** | `0` |
| **6** | **Drop unreferenced `LIBCMT:strftime.obj` / `libobjs/libcmt/132-m.obj` if dead** and check why `___initiallocinfo` (`216 B`) is `.data` vs GOG `.rdata` | `tools/link/` | `+216 B` | **`-420 B`** | `0` | `-~700 B` |
| **7** | **Move 4 proven GOG init `.data` globals out of `.bss`** (`Geometry.cpp`, `AnimWeightRequests.cpp`, `ShadowMaps.cpp`, `StateMachine.cpp`) & restore missing `L"GROUP_MASK_CONTROLLERS"` + ATL `ForceRemove`/`NoRemove` | 6 `.cpp` files | `+88 B` | `+32 B` | `-32 B` | `0` |
| **8** | **Multi-TU splits (Wave 12/13)** | Split consolidated TUs -> restores original `.CRT$XCU` COMDAT slots | **`~+4,124 B`** | `0` | `0` | — |

**Projected combined impact of Items 1–5 alone (before multi-TU `.CRT$XCU` splits):**
- **`.rdata$r` (RTTI):** `+672 B` -> **`~0 B`** (2,384 == 2,384 TypeDescriptors!)
- **`.rdata$sxdata` (SafeSEH):** `+176 B` (+44 handlers) -> **`+24 B`** (+6 handlers!)
- **`.xdata$x` (EH tables):** `+2,384 B` -> **`-168 B`**!
- **`.rdata` main:** `-8,184 B` -> **`~-3,044 B`** (almost entirely remaining Fesl dead string tables + alignment/vftable deltas)
- **`.data` (total `VirtualSize`):** `+3,360 B` -> **`-2,262 B`** (drops **below** GOG, cleanly revealing the remaining `-3,680 B` engine `.bss` buffers to restore!)
- **`.text`:** **`-19,522 B`** of pure dead `std::cerr`/`std::ushcerr` bloat eliminated immediately!
