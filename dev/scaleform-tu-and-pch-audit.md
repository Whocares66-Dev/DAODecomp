# Scaleform GFx Multi-TU Splitting & PCH Audit (Wave 18)

This document records the Wave 18 audit of `src/ThirdParty_Scaleform/` (Scaleform GFx 2.x, `libgfx.lib` / `libgkernel.lib`):
1. The **permanent non-PCH verdict** (corroborating `dev/pch-project-map.md` with exact repo-wide measurements),
2. The **multi-TU splitting pass** eliminating 16 major multi-cluster Scaleform translation units (**130 outlier functions** moved into **30** VA-clustered `.cpp` files; `250 -> 280` TUs, `4,422 / 4,422` annotated functions preserved with zero drops and zero duplicates), and
3. The **cast & stand-in audit** (`0` `fnptr cast`, `120 -> 111` `reinterpret_cast`).

---

## 1. Non-PCH Verdict: Keep `ThirdParty_Scaleform` Permanently Non-PCH

Do **not** create `ScaleformPCH.h` and do **not** add per-file `#pragma hdrstop` to `src/ThirdParty_Scaleform/*.cpp`. Four independent binary and compiler facts establish that Scaleform GFx was built non-PCH in BioWare's `DAOrigins.exe` (GOG 1.05) and must remain non-PCH:

### 1.1 Upstream Build Layout & Zero `#pragma hdrstop`
- Upstream Scaleform GFx 2.x (`libgfx.vcproj` / `libgkernel.vcproj`) is compiled without a precompiled header.
- Across all **280** `src/ThirdParty_Scaleform/*.cpp` files (`4,422` `// FUNCTION:` annotations), **0 / 280** files use `#pragma hdrstop` and all 4,422 functions byte-match without PCH suppression.

### 1.2 `GEXPORT` (`__declspec(dllexport)`) Export & `PchSym` Leak Hazard
GOG `DAOrigins.exe` exports **153** PE symbols, all originating from Scaleform's `GEXPORT` macro (`__declspec(dllexport)` when `GFC_BUILD_STATICLIB` is not defined). Nine core `include/gfx/` headers carry **180** `GEXPORT` annotations:

| Header | `GEXPORT` Count |
|---|---:|
| `include/gfx/GThreads.h` | 80 |
| `include/gfx/GColor.h` | 35 |
| `include/gfx/GFile.h` | 27 |
| `include/gfx/GMatrix2D.h` | 20 |
| `include/gfx/GImage.h` | 5 |
| `include/gfx/GTypes.h` | 5 |
| `include/gfx/GRefCount.h` | 4 |
| `include/gfx/GAtomic.h` | 2 |
| `include/gfx/GDebug.h` | 2 |
| **Total (9 headers)** | **180** |

- Putting any of these headers into a PCH without `GFC_BUILD_STATICLIB` leaks non-discardable exports and `-INCLUDE:___@@_PchSym_` directives into `<Name>PCH.obj`.
- Conversely, defining `GFC_BUILD_STATICLIB` strips `DAOrigins.exe`'s 153 real PE exports.

### 1.3 Declaration-Count Flaky Constructors (`dev/decl-count-flaky.txt`)
`src/ThirdParty_Scaleform/` hosts **3** of the repository's declaration-count-sensitive constructors (VC8 breaks register-allocation ties on internal symbol index `mod 64`):

| Address | Function | Translation Unit | Sensitivity |
|---|---|---|---|
| `0x0093BF20` | `GASGlobalContext::GASGlobalContext` | `src/ThirdParty_Scaleform/GFxAction.cpp` | Tie between `GFC_REFCOUNT_KEY1/KEY2` for `edi` after `+0x133` (46 bytes) |
| `0x00943490` | `GFxStaticTextCharacter::GFxStaticTextCharacter` | `src/ThirdParty_Scaleform/GFxStaticTextCharacter.cpp` | `esi`/`ebp` stack-load swap after `+0x4a2` (9 bytes) |
| `0x009700C0` | `GFxButtonCharacter::GFxButtonCharacter` | `src/ThirdParty_Scaleform/GFxButtonCharacter.cpp` | Independent `mov esi,[esp+0x30]` scheduled 4 bytes later |

Keeping Scaleform non-PCH avoids perturbing any of these three constructors' include closures (and obeys `AGENTS.md` §3: never pad declarations).

### 1.4 Compiler Flag & Debug-Bucket Heterogeneity
Across the **280** post-split `src/ThirdParty_Scaleform/*.cpp` translation units:

| `// FLAGS:` Configuration | TU Count |
|---|---:|
| `/O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS` (no `/EHsc`) | 148 |
| `/O2 /Ob1 /Oy /GS /Gy /GF /MT /GR` (no `/EHsc`) | 101 |
| Default project flags (includes `/EHsc`) | 29 |
| `/O2 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS` (no `/Ob1`, no `/EHsc`) | 2 |
| **Total** | **280** |

Debug-info bucket classification (`dev/debug-info-buckets.tsv`):
- **Bucket A (no debug info):** **273** TUs (`libgfx.lib` / `libgkernel.lib`, `0x00416D60..0x0041CAD0` and `0x0090A570..0x009F4800`).
- **Bucket B (`/Z7`):** **7** engine-emitted Scaleform header/bridge TUs (`GFxImageCopy.cpp`, `GFxState.cpp`, `GFxStateBag.cpp`, `GPtr.cpp`, plus the **3** newly split TUs `GMatrix2DSwap.cpp` at `0x00402AB0`, `GFxJpegSupportCtor.cpp` at `0x00510E80`, and `GFxLogBaseDtor.cpp` at `0x00511010`). Splitting those 3 out of Bucket A Scaleform TUs automatically placed them in their authentic Bucket B ranges (`EclipseApp` and `GUI-Engine/ScaleformBridge`).

---

## 2. Wave 18 Multi-TU Splitting Results

Many consolidated Scaleform `.cpp` files accumulated header-inline COMDATs, explicit template instantiations, and cross-subsystem ICF stubs whose exe VAs lie `> 0x10000` bytes away from the TU's primary out-of-line cluster. Under No-`/ORDER` linking (`tools/link/layout.py`), those misplaced COMDATs emit inside the wrong module's VA window (and cross-subsystem singletons at `0x0040xxxx`–`0x0073xxxx` pull Bucket B / ICF functions into Bucket A Scaleform objects).

Wave 18 split **16** of the highest-impact multi-cluster Scaleform TUs into **30** new VA-clustered TUs (**130** outlier functions separated; every modified and new file verified with `python tools/daocheck.py` at **0 bytes differ, 0 ref errors**):

| Parent TU Split | Primary VA Range Retained | New Split TU(s) Created | Outlier Fns Moved |
|---|---|---|---:|
| `GASEnvironment.cpp` | `0x00930C90..0x00942E40` (57 fns) | `GASEnvironmentTextComdats.cpp` (`0x0091FA10..0x0092FD10`, 6), `GASEnvironmentCtor.cpp` (`0x0096C8C0`, 1 + 3 from `GFxAction.cpp`) | 7 |
| `GFxAction.cpp` | `0x0092F9F0..0x0093DF70` (152 fns) | `GFxActionEmptyCtor.cpp` (`0x005BDCF0`, 1), `GFxLoadProcessGetStream.cpp` (`0x00910170`, 1), `GFxActionTextComdats.cpp` (`0x0091F910..0x00928250`, 3), `GASEnvironmentCtor.cpp` (`0x0096B440..0x0096C7F0`, 3), `GFxActionHashComdat.cpp` (`0x00972830`, 1), `GASValueIsPrimitive.cpp` (`0x00982910`, 1) | 10 |
| `GFxTextDocView.cpp` | `0x00979560..0x00998530` (122 fns) | `GFxTextDocViewTextComdats.cpp` (`0x00920660..0x0092B740`, 24) | 24 |
| `GASValue.cpp` | `0x00982930..0x00984C40` (42 fns) | `GASValueTextComdats.cpp` (`0x0091F990..0x0092FC90`, 16) | 16 |
| `GFxLogBase.cpp` | `0x0090C4A0..0x0091DE10` (12 fns) | `GFxLogBaseDtor.cpp` (`0x00511010`, 1, Bucket B), `GFxLogBaseAction.cpp` (`0x00931790..0x00934020`, 7), `GFxLogBaseShape.cpp` (`0x009470E0..0x0094F110`, 2), `GFxLogBaseCharacter.cpp` (`0x00965C70..0x00966ED0`, 4), `GFxLogBaseCharacterDtor.cpp` (`0x0097B760`, 1) | 15 |
| `GFxASCharacter.cpp` | `0x0097AFA0..0x0097FC40` (62 fns) | `GFxASCharacterTextComdats.cpp` (`0x0091FC80..0x0092A650`, 12 + `0x0091FCF0` from `GFxSprite.cpp`) | 12 |
| `GFxCharacter.cpp` | `0x0097B020..0x0097C1B0` (20 fns) | `GFxCharacterTextComdats.cpp` (`0x0091FBA0..0x0092AB10`, 9) | 9 |
| `GFxMovieRoot.cpp` | `0x0094D0E0..0x00966FA0` (163 fns) | `GFxMovieRootEarlyComdats.cpp` (`0x009272E0..0x00935230`, 6), `GFxMovieRootLateComdats.cpp` (`0x0097C0A0..0x0097F170`, 3) | 9 |
| `GASObject.cpp` | `0x0099ADD0..0x0099DC90` (49 fns + 1 `.text$yc`) | `GASObjectEarlyComdats.cpp` (`0x00920440..0x00926390`, 5), `GASStringHashFindCaseCheck.cpp` (`0x00938E40`, 1), `GASObjectRawLookupComdats.cpp` (`0x00984160..0x00984D40`, 2), `GASObjectGetMember.cpp` (`0x009C7860`, 1) | 9 |
| `GASString.cpp` | `0x0097FCD0..0x00980CF0` (32 fns) | `GASStringTextComdats.cpp` (`0x0091F920..0x0092F9C0`, 6) | 6 |
| `GFxStyledText.cpp` | `0x00984E80..0x009907F0` (122 fns) | `GFxStyledTextComdats.cpp` (`0x0091FAC0..0x00925160`, 5) | 5 |
| `GFxSprite.cpp` | `0x0095AFF0..0x0096E980` (166 fns) | `GFxSpriteGetMovieRoot.cpp` (`0x0042F990`, 1), `GASMovieClipObjectDtor.cpp` (`0x00939E70..0x0093BD70`, 2), + `0x0091FCF0` into `GFxASCharacterTextComdats.cpp` | 4 |
| `GMatrix2D.cpp` | `0x009778F0..0x00978020` (21 fns) | `GMatrix2DSwap.cpp` (`0x00402AB0`, 1, Bucket B) | 1 |
| `GFxTagLoaders.cpp` | `0x009100C0..0x00912770` (37 fns) | `GFxTagNullLoader.cpp` (`0x00738C90`, 1) | 1 |
| `GFxJpegSupport.cpp` | `0x0090CB00..0x0090CC40` (5 fns) | `GFxJpegSupportCtor.cpp` (`0x00510E80`, 1, Bucket B) | 1 |
| `GFxFontDataCompactedSwf.cpp` | `0x0095DD90..0x009619F0` (9 fns) | `GFxFontDataCompactedSwfGlyphCount.cpp` (`0x0042F950`, 1) | 1 |
| **Total (16 parent TUs)** | **All 16 reduced to 1 main-`.text` cluster** | **30 new split TUs** (`250 -> 280` total) | **130** |

- **Annotation parity:** `4,422` unique `// FUNCTION:` annotations before (`250` files) == `4,422` unique `// FUNCTION:` annotations after (`280` files); **0 dropped, 0 added, 0 duplicated**.
- **Flaky constructor verified:** `GFxAction.cpp` (`0x0093BF20 GASGlobalContext::GASGlobalContext`) remains **100% `MATCH`** (`152 / 152` functions).

---

## 3. Cast & Stand-In Cleanup

- **`fnptr cast` in `src/ThirdParty_Scaleform/`:** **0** (already clean).
- **`reinterpret_cast` in `src/ThirdParty_Scaleform/`:** **120 -> 111** (**-9**).
  - Replaced all 9 `reinterpret_cast<const *Command *>(commandArg)` casts on `const void *commandArg` in `GFxTextDocView::EditCommand` (`src/ThirdParty_Scaleform/GFxTextDocView.cpp`, `0x00992550`) with `static_cast<const *Command *>(commandArg)` (verified byte-identical via `daocheck.py`).
  - Remaining 111 `reinterpret_cast` occurrences in Scaleform are genuine type-punning / embedded-member `offsetof` / raw buffer casts (e.g. `GFxEditTextCharacter::TextDocListener` owner recovery, `GASActionBuffer` raw hash-entry punning, `GFxResourceHandle` tagged union, `GTextureImplNode::pHandlerArray`, `GFxEdgeAAGen` vertex aliasing) where VC8 codegen requires preserving the existing expression shape.

---

## 4. Remaining Multi-Cluster Scaleform TUs (Follow-Up Queue)

After Wave 18, **54** Scaleform TUs still have `> 1` main-`.text` cluster (gap `> 0x10000`, `128` total non-primary outlier functions, down from `70` TUs / `257` outlier functions). The top 10 remaining candidates for any future pass are:

| File | Clusters | Outlier Fns | Main-`.text` Span | Notes |
|---|---:|---:|---:|---|
| `GHashTemplateInstantiations.cpp` | 3 | 19 | `0x065720` | Synthetic template-instantiation file (`0x00918BE0..0x0097E300`) |
| `GFxTextLineBuffer.cpp` | 4 | 12 | `0x08F9B0` | Early/mid header-inline COMDATs (`0x00922FC0`, `0x00972550`, `0x00990840`) |
| `GASPrototype.cpp` | 4 | 10 | `0x0AAED0` | Early template/inline COMDATs (`0x009200A0`, `0x0096A330`, `0x009826E0`) |
| `GFxTextParagraphFormat.cpp` | 3 | 5 | `0x080440` | Early getters (`0x00920570`, `0x00984EA0`) |
| `GFxFontManager.cpp` | 3 | 4 | `0x07FC30` | Early inline COMDATs (`0x009204C0`, `0x0094DDF0`) |
| `GASNumberUtil.cpp` | 2 | 4 | `0x093040` | Early inline helpers (`0x0091FDE0..0x0092FDA0`) |
| `GRenderer.cpp` | 4 | 3 | `0x10AB20` | 3 scattered COMDATs (`0x00915B20`, `0x0092AAD0`, `0x00A20640`) |
| `GFxButtonCharacter.cpp` | 3 | 3 | `0x542110` | Contains flaky ctor `0x009700C0`; test carefully if splitting `0x0042F980..0x0042F9C0` |
| `GFxImageResource.cpp` | 3 | 3 | `0x462780` | `0x00518760..0x00518780` (Bucket B `GetWidth`/`GetHeight`) + `0x0097AEE0` |
| `GASMouse.cpp` | 3 | 3 | `0x0A0960` | Early COMDATs (`0x00920130`, `0x00936D30`) |
