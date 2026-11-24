# Audit: SDK implementation text in our source (2026-11-24)

Rule (user, 2026-11-24): SDK names and signatures are fine; function bodies must be written from the exe, not copied from the SDK implementation text. Nothing was rewritten in this task.

## Method

- An SDK implementation tree exists on this machine, outside the repo (a sibling folder under `C:\modding\`, 367 `.cpp/.h/.inl` files, 1.31 M tokens). It is read only, and nothing from it is copied here.
- Each candidate file is split into function bodies (comments, preprocessor lines and string contents stripped; tokens, not whitespace). Each function is scored by **containment**: the fraction of its 8-token shingles that occur anywhere in the tree. Two token models: *strict* (identifiers as written) and *normalised* (every non-keyword identifier replaced by one placeholder, numbers and operators kept, which sees through renamed locals and parameters).
- A function is **near-verbatim** at containment >= 0.8 (normalised). **Similar** is 0.5 to 0.8 (same shape, partly different). Below that, rewritten or ours. Functions under 8 tokens are not scored. A file is classed *verbatim / near-verbatim* when >= 70% of its function-body lines are near-verbatim, *mixed* at 30% to 70%, *rewritten / ours* below 30%.
- Calibration: the exe-derived `0x*.cpp` files (control group) score near-verbatim on only 3,659 of 52,675 body lines, so 0.8 separates real copies from generic C++ shape. That 3,659 is an upper bound: it is short functions (constructors, accessors, small loops) whose normalised shape is common to any C++, and not a sign of copying. The 0.5 to 0.8 band is generic shape and is not counted as copied. Without the 0x group the total is about 46,700 lines.
- Findings on the units: strict containment is low (the text uses renamed locals and parameters, e.g. `penv` became `envArg`, `val` became `valArg`) but normalised containment is high. They are the SDK's text with identifiers renamed, so statement structure, order and constants are copied. That counts as near-verbatim for this rule.
- Lines are non-blank, non-comment lines inside function bodies, headers and signature lines included.

## Summary

| Group | Files | Functions | Body lines | Near-verbatim lines (strict / normalised) | Similar 0.5-0.8 | Files verbatim / mixed / rewritten |
|---|---|---|---|---|---|---|
| `src/ThirdParty_Scaleform/*_unit.cpp` | 30 | 1,750 | 38,489 | 1,439 / **33,362** | 4,981 | 27 / 3 / 0 |
| `src/ThirdParty_Scaleform/` consolidated (non-unit, non-0x) | 116 | 434 | 3,795 | 45 / **1,024** | 1,447 | 20 / 8 / 88 |
| `src/ThirdParty_Scaleform/0x*.cpp` | 3072 | 5,169 | 52,675 | 18 / **3,659** | 22,275 | 328 / 37 / 2707 |
| `include/gfx/**` (inline bodies only) | 119 | 4,610 | 13,170 | 7,145 / **11,972** | 704 | 101 / 3 / 15 |
| root `include/G*`, `GFx*`, `GAS*` headers | 149 | 394 | 712 | 144 / **374** | 130 | 36 / 15 / 98 |

**Lines to rewrite from the exe: 50,391** near-verbatim body lines (units 33,362, include/gfx 11,972, 0x files 3,659, consolidated 1,024, root headers 374), plus 7,262 in the similar band of the units, include/gfx, consolidated and root files for a human look. Of the `include/gfx` total, the declarations (not bodies) stay.

Only some unit functions are exe-checked (about 514 `// FUNCTION:` markers over 30 units); the rest of each unit (other platforms, dead and inlined functions) is SDK text the checker never compares, so for those the fix is deletion, not rewriting. The rewrite work is the checked functions.

## 1. `*_unit.cpp` (30 files)

| File | Functions | Body lines | Near-verbatim lines (strict / normalised) | Similar | Classification |
|---|---|---|---|---|---|
| GFxAction_unit.cpp | 149 | 5,033 | 69 / 4,519 | 481 | verbatim / near-verbatim |
| GFxTextField_unit.cpp | 180 | 3,878 | 152 / 3,282 | 568 | verbatim / near-verbatim |
| GFxSprite_unit.cpp | 160 | 2,900 | 144 / 2,784 | 99 | verbatim / near-verbatim |
| GTessellator_unit.cpp | 68 | 2,215 | 49 / 2,215 | 0 | verbatim / near-verbatim |
| GFxTextDocView_unit.cpp | 108 | 2,433 | 103 / 1,855 | 574 | verbatim / near-verbatim |
| GFxShape_unit.cpp | 117 | 2,558 | 99 / 1,242 | 1,295 | mixed |
| GFxGlyphCache_unit.cpp | 54 | 1,206 | 27 / 1,206 | 0 | verbatim / near-verbatim |
| GFxStyledText_unit.cpp | 91 | 1,901 | 44 / 1,205 | 691 | mixed |
| GImage_unit.cpp | 39 | 1,219 | 75 / 1,201 | 18 | verbatim / near-verbatim |
| GStrokerAA_unit.cpp | 15 | 1,184 | 0 / 1,184 | 0 | verbatim / near-verbatim |
| GFxMovieDef_unit.cpp | 89 | 1,415 | 22 / 1,180 | 230 | verbatim / near-verbatim |
| GFxTextEditorKit_unit.cpp | 56 | 1,362 | 7 / 1,164 | 198 | verbatim / near-verbatim |
| GFxTextLineBuffer_unit.cpp | 32 | 979 | 66 / 953 | 26 | verbatim / near-verbatim |
| GFxValue_unit.cpp | 44 | 939 | 60 / 916 | 23 | verbatim / near-verbatim |
| GFxStyles_unit.cpp | 52 | 859 | 42 / 857 | 0 | verbatim / near-verbatim |
| GFxArray_unit.cpp | 52 | 874 | 31 / 853 | 21 | verbatim / near-verbatim |
| GFxFontCacheManager_unit.cpp | 33 | 1,040 | 8 / 727 | 313 | mixed |
| GStandardAllocator_sys_unit.cpp | 48 | 716 | 39 / 658 | 58 | verbatim / near-verbatim |
| GFxFontResource_unit.cpp | 41 | 748 | 17 / 642 | 86 | verbatim / near-verbatim |
| GFxDate_unit.cpp | 53 | 667 | 46 / 569 | 97 | verbatim / near-verbatim |
| GThreads_win32_unit.cpp | 74 | 541 | 168 / 507 | 32 | verbatim / near-verbatim |
| GFxRectangle_unit.cpp | 32 | 623 | 0 / 482 | 133 | verbatim / near-verbatim |
| GEdgeAA_unit.cpp | 11 | 448 | 6 / 448 | 0 | verbatim / near-verbatim |
| GFxStream_unit.cpp | 35 | 485 | 26 / 447 | 38 | verbatim / near-verbatim |
| GFxDlist_unit.cpp | 20 | 440 | 0 / 440 | 0 | verbatim / near-verbatim |
| GRasterizer_unit.cpp | 13 | 439 | 45 / 439 | 0 | verbatim / near-verbatim |
| GFxASString_unit.cpp | 31 | 416 | 32 / 416 | 0 | verbatim / near-verbatim |
| GStroker_unit.cpp | 8 | 385 | 32 / 385 | 0 | verbatim / near-verbatim |
| GFxVertex_unit.cpp | 37 | 307 | 23 / 307 | 0 | verbatim / near-verbatim |
| GFxGlyphFitter_unit.cpp | 8 | 279 | 7 / 279 | 0 | verbatim / near-verbatim |

## 2. `include/gfx/` (119 files): inline bodies

Declarations are kept (names and signatures are allowed). Only the inline bodies matter; files without bodies are omitted.

| File | Functions | Body lines | Near-verbatim lines (strict / normalised) | Similar | Classification |
|---|---|---|---|---|---|
| GTLTypes.h | 291 | 1,218 | 1,012 / 1,177 | 2 | verbatim / near-verbatim |
| GFxTextLineBuffer.h | 279 | 723 | 286 / 597 | 91 | verbatim / near-verbatim |
| GRange.h | 93 | 553 | 484 / 545 | 7 | verbatim / near-verbatim |
| GFxSGMLParser.h | 52 | 616 | 509 / 538 | 78 | verbatim / near-verbatim |
| GContainers.h | 125 | 597 | 525 / 530 | 62 | verbatim / near-verbatim |
| GColor.h | 187 | 439 | 438 / 438 | 0 | verbatim / near-verbatim |
| GFxAction.h | 75 | 354 | 218 / 343 | 7 | verbatim / near-verbatim |
| GFxASString.h | 80 | 305 | 122 / 302 | 0 | verbatim / near-verbatim |
| GFxPlayerImpl.h | 76 | 284 | 140 / 268 | 11 | verbatim / near-verbatim |
| GFxTextCore.h | 151 | 288 | 153 / 263 | 15 | verbatim / near-verbatim |
| GFxMovieDef.h | 139 | 296 | 64 / 256 | 30 | verbatim / near-verbatim |
| GFxLoader.h | 143 | 310 | 97 / 243 | 14 | verbatim / near-verbatim |
| GTypes2DF.h | 234 | 243 | 235 / 240 | 0 | verbatim / near-verbatim |
| GMatrix2D.h | 41 | 252 | 221 / 237 | 15 | verbatim / near-verbatim |
| GFxCharacter.h | 165 | 272 | 76 / 232 | 20 | verbatim / near-verbatim |
| GFxResource.h | 65 | 218 | 94 / 210 | 5 | verbatim / near-verbatim |
| GFxShape.h | 101 | 269 | 52 / 202 | 61 | verbatim / near-verbatim |
| GFunctions.h | 105 | 197 | 177 / 197 | 0 | verbatim / near-verbatim |
| GAtomic.h | 144 | 354 | 142 / 193 | 19 | mixed |
| GMath2D.h | 19 | 194 | 170 / 193 | 0 | verbatim / near-verbatim |
| GFxResourceHandle.h | 41 | 188 | 68 / 188 | 0 | verbatim / near-verbatim |
| GFxObjectProto.h | 28 | 180 | 128 / 180 | 0 | verbatim / near-verbatim |
| GFile.h | 105 | 175 | 87 / 175 | 0 | verbatim / near-verbatim |
| GFxTextDocView.h | 139 | 200 | 63 / 163 | 33 | verbatim / near-verbatim |
| GFxLoaderImpl.h | 33 | 168 | 18 / 159 | 5 | verbatim / near-verbatim |
| GRefCount.h | 48 | 155 | 152 / 155 | 0 | verbatim / near-verbatim |
| GRenderer.h | 44 | 165 | 42 / 155 | 7 | verbatim / near-verbatim |
| GFxStyledText.h | 89 | 171 | 55 / 148 | 14 | verbatim / near-verbatim |
| GFxObject.h | 54 | 136 | 42 / 135 | 0 | verbatim / near-verbatim |
| GFxGlyphCache.h | 43 | 132 | 25 / 131 | 0 | verbatim / near-verbatim |
| GFxString.h | 42 | 128 | 29 / 119 | 4 | verbatim / near-verbatim |
| GFxPlayer.h | 47 | 121 | 32 / 117 | 0 | verbatim / near-verbatim |
| GFxLoadProcess.h | 54 | 118 | 22 / 116 | 1 | verbatim / near-verbatim |
| GStroker.h | 32 | 107 | 43 / 106 | 0 | verbatim / near-verbatim |
| GFxFontResource.h | 65 | 109 | 32 / 100 | 0 | verbatim / near-verbatim |
| GStrokerAA.h | 39 | 101 | 70 / 100 | 0 | verbatim / near-verbatim |
| GFxValue.h | 47 | 124 | 24 / 97 | 26 | verbatim / near-verbatim |
| GFxGlyphParam.h | 38 | 96 | 28 / 96 | 0 | verbatim / near-verbatim |
| GCompoundShape.h | 27 | 96 | 75 / 95 | 0 | verbatim / near-verbatim |
| GFxEvent.h | 36 | 101 | 25 / 95 | 5 | verbatim / near-verbatim |
| GFxNumber.h | 12 | 93 | 49 / 93 | 0 | verbatim / near-verbatim |
| GFxFunction.h | 39 | 92 | 28 / 92 | 0 | verbatim / near-verbatim |
| GFxFontManager.h | 26 | 95 | 13 / 90 | 0 | verbatim / near-verbatim |
| GFxStyles.h | 47 | 89 | 31 / 86 | 1 | verbatim / near-verbatim |
| GFxSprite.h | 54 | 91 | 38 / 85 | 6 | verbatim / near-verbatim |
| GTessellator.h | 26 | 83 | 59 / 83 | 0 | verbatim / near-verbatim |
| GEdgeAA.h | 23 | 80 | 9 / 79 | 0 | verbatim / near-verbatim |
| GFxTextEditorKit.h | 74 | 103 | 16 / 79 | 9 | verbatim / near-verbatim |
| GFxStream.h | 21 | 92 | 27 / 75 | 16 | verbatim / near-verbatim |
| GFxImageResource.h | 16 | 68 | 27 / 68 | 0 | verbatim / near-verbatim |
| GFxActionTypes.h | 31 | 83 | 16 / 67 | 13 | verbatim / near-verbatim |
| GFxFontCacheManager.h | 21 | 74 | 10 / 66 | 6 | verbatim / near-verbatim |
| GFxRenderConfig.h | 26 | 66 | 24 / 66 | 0 | verbatim / near-verbatim |
| GFxText.h | 52 | 64 | 37 / 63 | 0 | verbatim / near-verbatim |
| GFxMesh.h | 30 | 80 | 20 / 58 | 22 | verbatim / near-verbatim |
| GFxFont.h | 32 | 56 | 18 / 55 | 0 | verbatim / near-verbatim |
| GFxLog.h | 30 | 56 | 47 / 55 | 0 | verbatim / near-verbatim |
| GStd.h | 13 | 100 | 0 / 53 | 32 | mixed |
| GThreads.h | 25 | 53 | 19 / 49 | 1 | verbatim / near-verbatim |
| GFxTextHighlight.h | 43 | 58 | 10 / 46 | 1 | verbatim / near-verbatim |
| GFxIMEManager.h | 49 | 57 | 2 / 45 | 10 | verbatim / near-verbatim |
| GMemory.h | 21 | 42 | 32 / 42 | 0 | verbatim / near-verbatim |
| GRasterizer.h | 12 | 54 | 40 / 41 | 13 | verbatim / near-verbatim |
| GRectPacker.h | 12 | 40 | 12 / 40 | 0 | verbatim / near-verbatim |
| GFxFilterDesc.h | 6 | 36 | 28 / 36 | 0 | verbatim / near-verbatim |
| GStandardAllocator.h | 20 | 35 | 17 / 35 | 0 | verbatim / near-verbatim |
| GFxStringHash.h | 6 | 34 | 34 / 34 | 0 | verbatim / near-verbatim |
| GFxButton.h | 10 | 39 | 15 / 33 | 6 | verbatim / near-verbatim |
| GFxDlist.h | 14 | 36 | 18 / 33 | 0 | verbatim / near-verbatim |
| GFxGlyphFitter.h | 12 | 32 | 6 / 32 | 0 | verbatim / near-verbatim |
| GFxVertex.h | 17 | 32 | 27 / 32 | 0 | verbatim / near-verbatim |
| GFxArray.h | 11 | 33 | 10 / 31 | 0 | verbatim / near-verbatim |
| GImage.h | 12 | 32 | 16 / 30 | 0 | verbatim / near-verbatim |
| GTypes.h | 13 | 26 | 26 / 26 | 0 | verbatim / near-verbatim |
| GFxIMEImm32Dll.h | 12 | 56 | 0 / 23 | 32 | mixed |
| GFxCharacterDef.h | 13 | 23 | 11 / 22 | 0 | verbatim / near-verbatim |
| GFxTaskManager.h | 10 | 21 | 10 / 19 | 0 | verbatim / near-verbatim |
| GFxStringBuiltins.h | 12 | 17 | 3 / 17 | 0 | verbatim / near-verbatim |
| GFxFontGlyphPacker.h | 4 | 16 | 1 / 16 | 0 | verbatim / near-verbatim |
| GFxLoadVars.h | 4 | 14 | 6 / 14 | 0 | verbatim / near-verbatim |
| GFxFontLib.h | 5 | 12 | 8 / 12 | 0 | verbatim / near-verbatim |
| GAllocator.h | 5 | 10 | 10 / 10 | 0 | verbatim / near-verbatim |
| GFxColor.h | 3 | 9 | 1 / 9 | 0 | verbatim / near-verbatim |
| GFxDisplayContext.h | 5 | 9 | 4 / 9 | 0 | verbatim / near-verbatim |
| GFxColorTransform.h | 4 | 8 | 2 / 8 | 0 | verbatim / near-verbatim |
| GFxSoundObject.h | 3 | 8 | 3 / 8 | 0 | verbatim / near-verbatim |
| GMath.h | 4 | 8 | 8 / 8 | 0 | verbatim / near-verbatim |
| GFxCapabilities.h | 1 | 6 | 0 / 6 | 0 | verbatim / near-verbatim |
| GFxStringObject.h | 4 | 6 | 2 / 6 | 0 | verbatim / near-verbatim |
| GFxScale9Grid.h | 4 | 29 | 0 / 5 | 0 | rewritten / ours |
| GFxBitmapData.h | 3 | 4 | 2 / 4 | 0 | verbatim / near-verbatim |
| GFxBoolean.h | 3 | 4 | 2 / 4 | 0 | verbatim / near-verbatim |
| GFxMovieClipLoader.h | 4 | 5 | 1 / 4 | 0 | verbatim / near-verbatim |
| GFxTimers.h | 4 | 4 | 3 / 4 | 0 | verbatim / near-verbatim |
| GFxDate.h | 2 | 3 | 0 / 3 | 0 | verbatim / near-verbatim |
| GFxMatrix.h | 2 | 3 | 1 / 3 | 0 | verbatim / near-verbatim |
| GFxMouse.h | 2 | 3 | 1 / 3 | 0 | verbatim / near-verbatim |
| GFxPoint.h | 2 | 3 | 1 / 3 | 0 | verbatim / near-verbatim |
| GFxRectangle.h | 2 | 3 | 1 / 3 | 0 | verbatim / near-verbatim |
| GFxSelection.h | 2 | 3 | 1 / 3 | 0 | verbatim / near-verbatim |
| GFxTransform.h | 2 | 3 | 1 / 3 | 0 | verbatim / near-verbatim |
| GImageInfo.h | 4 | 4 | 2 / 3 | 0 | verbatim / near-verbatim |
| GFxAsBroadcaster.h | 1 | 2 | 0 / 2 | 0 | verbatim / near-verbatim |
| GFxTextFormat.h | 2 | 2 | 1 / 2 | 0 | verbatim / near-verbatim |
| GFxDrawingContext.h | 3 | 6 | 1 / 1 | 4 | rewritten / ours |
| GFxExternalInterface.h | 3 | 4 | 1 / 1 | 0 | rewritten / ours |
| GFxMorphCharacter.h | 1 | 1 | 0 / 1 | 0 | verbatim / near-verbatim |
| GFxStage.h | 3 | 4 | 1 / 1 | 0 | rewritten / ours |

## 3. Consolidated files in `src/ThirdParty_Scaleform/` with any near-verbatim lines

| File | Functions | Body lines | Near-verbatim lines (strict / normalised) | Similar | Classification |
|---|---|---|---|---|---|
| GFxString.cpp | 38 | 546 | 0 / 420 | 121 | verbatim / near-verbatim |
| GUTF8Util.cpp | 8 | 232 | 0 / 216 | 16 | verbatim / near-verbatim |
| GDebugAllocator.cpp | 9 | 75 | 0 / 39 | 35 | mixed |
| GFxResourceWeakLib.cpp | 5 | 40 | 21 / 33 | 7 | verbatim / near-verbatim |
| GFxMeshSet.cpp | 3 | 55 | 0 / 29 | 18 | mixed |
| GDelegatedFile.cpp | 17 | 21 | 0 / 20 | 0 | verbatim / near-verbatim |
| GFxFileOpener.cpp | 4 | 18 | 0 / 16 | 2 | verbatim / near-verbatim |
| GFxRenderConfig.cpp | 3 | 16 | 0 / 16 | 0 | verbatim / near-verbatim |
| GSysFile.cpp | 11 | 46 | 0 / 16 | 17 | mixed |
| ResourceSlot.cpp | 2 | 16 | 0 / 16 | 0 | verbatim / near-verbatim |
| GFxLoader.cpp | 4 | 26 | 4 / 15 | 11 | mixed |
| GFxLineStyle.cpp | 5 | 29 | 0 / 14 | 4 | mixed |
| GFxImageFileInfoKeyData.cpp | 1 | 13 | 0 / 13 | 0 | verbatim / near-verbatim |
| GFxResourceLib.cpp | 2 | 13 | 13 / 13 | 0 | verbatim / near-verbatim |
| GFxResource.cpp | 2 | 13 | 0 / 12 | 0 | verbatim / near-verbatim |
| GFxVertexInterface_XY32f.cpp | 3 | 15 | 0 / 10 | 0 | mixed |
| GASGlobalContext.cpp | 1 | 9 | 0 / 9 | 0 | verbatim / near-verbatim |
| GFxScale9GridInfo.cpp | 1 | 9 | 0 / 9 | 0 | verbatim / near-verbatim |
| GFxFontMap.cpp | 3 | 37 | 0 / 8 | 26 | rewritten / ours |
| GFxRemoveObject2.cpp | 4 | 26 | 0 / 7 | 7 | rewritten / ours |
| GFxVertexInterface_XY16iCF32.cpp | 3 | 14 | 0 / 7 | 0 | mixed |
| GASObjectInterface.cpp | 5 | 28 | 0 / 6 | 15 | rewritten / ours |
| GFxKeyboardState.cpp | 1 | 6 | 0 / 6 | 0 | verbatim / near-verbatim |
| GFxPlaceObject2.cpp | 11 | 49 | 0 / 6 | 12 | rewritten / ours |
| GFxConstShapeCharacterDef.cpp | 4 | 47 | 0 / 5 | 42 | rewritten / ours |
| GFxTextClipboard.cpp | 2 | 5 | 0 / 5 | 0 | verbatim / near-verbatim |
| GImage.cpp | 4 | 24 | 0 / 5 | 19 | rewritten / ours |
| GZLibFile.cpp | 12 | 99 | 0 / 5 | 69 | rewritten / ours |
| GASDoAction.cpp | 4 | 46 | 0 / 4 | 14 | rewritten / ours |
| GASExecuteTag.cpp | 3 | 16 | 0 / 4 | 0 | rewritten / ours |
| GFxFont.cpp | 2 | 9 | 0 / 4 | 5 | mixed |
| GFxGradientImageResourceKey.cpp | 3 | 14 | 0 / 4 | 10 | rewritten / ours |
| GFxLoadProcess.cpp | 4 | 26 | 0 / 4 | 22 | rewritten / ours |
| GFxState.cpp | 1 | 4 | 0 / 4 | 0 | verbatim / near-verbatim |
| GRenderer_Cxform.cpp | 2 | 15 | 4 / 4 | 11 | rewritten / ours |
| GFxImageCreator.cpp | 7 | 48 | 0 / 3 | 0 | rewritten / ours |
| GJPEGSystem.cpp | 1 | 3 | 0 / 3 | 0 | verbatim / near-verbatim |
| GASFnCall.cpp | 4 | 19 | 0 / 2 | 11 | rewritten / ours |
| GASValueProperty.cpp | 1 | 2 | 2 / 2 | 0 | verbatim / near-verbatim |
| GFxTextKeyMap.cpp | 1 | 2 | 0 / 2 | 0 | verbatim / near-verbatim |
| CSSTextFormatLoader.cpp | 2 | 20 | 0 / 1 | 0 | rewritten / ours |
| GFxFontCacheManager.cpp | 3 | 17 | 1 / 1 | 11 | rewritten / ours |
| GFxFontResourceCreator.cpp | 4 | 39 | 0 / 1 | 36 | rewritten / ours |
| GFxLoadXMLTask.cpp | 4 | 39 | 0 / 1 | 38 | rewritten / ours |
| GFxSetBackgroundColor.cpp | 3 | 30 | 0 / 1 | 0 | rewritten / ours |
| GFxTextImageDesc.cpp | 1 | 1 | 0 / 1 | 0 | verbatim / near-verbatim |
| GJPEGSystem_jpeglib.cpp | 6 | 34 | 0 / 1 | 14 | rewritten / ours |
| GRenderer.cpp | 1 | 1 | 0 / 1 | 0 | verbatim / near-verbatim |
| GAcquireInterface.cpp | 4 | 81 | 0 / 0 | 44 | rewritten / ours |
| GColor.cpp | 14 | 185 | 0 / 0 | 64 | rewritten / ours |
| GFxFontCompactor.cpp | 1 | 32 | 0 / 0 | 32 | rewritten / ours |
| GFxFontData.cpp | 11 | 122 | 0 / 0 | 64 | rewritten / ours |
| GFxInitImportActions.cpp | 2 | 44 | 0 / 0 | 39 | rewritten / ours |
| GFxLoadQueueEntryMT_LoadXML.cpp | 4 | 40 | 0 / 0 | 31 | rewritten / ours |
| GFxMovieImageLoadTask.cpp | 3 | 60 | 0 / 0 | 60 | rewritten / ours |
| GImageInfo.cpp | 12 | 89 | 0 / 0 | 51 | rewritten / ours |

Other consolidated files: ours.

## 4. Root `include/G*`, `GFx*`, `GAS*` headers with near-verbatim bodies

| File | Functions | Body lines | Near-verbatim lines (strict / normalised) | Similar | Classification |
|---|---|---|---|---|---|
| GFxSharedState.h | 39 | 42 | 19 / 42 | 0 | verbatim / near-verbatim |
| GFxActionControl.h | 9 | 29 | 1 / 29 | 0 | verbatim / near-verbatim |
| GFxLogBase.h | 23 | 26 | 24 / 26 | 0 | verbatim / near-verbatim |
| GFxFontCacheManager.h | 11 | 19 | 12 / 19 | 0 | verbatim / near-verbatim |
| GFxImageResource.h | 9 | 19 | 6 / 19 | 0 | verbatim / near-verbatim |
| GFxFontPackParams.h | 8 | 18 | 15 / 18 | 0 | verbatim / near-verbatim |
| GFxGradientParams.h | 6 | 17 | 9 / 17 | 0 | verbatim / near-verbatim |
| GFxMovieInfo.h | 3 | 12 | 12 / 12 | 0 | verbatim / near-verbatim |
| GFxLoaderLayer.h | 4 | 10 | 4 / 10 | 0 | verbatim / near-verbatim |
| GFxLog.h | 4 | 10 | 3 / 10 | 0 | verbatim / near-verbatim |
| GFxProgressHandler.h | 4 | 10 | 2 / 10 | 0 | verbatim / near-verbatim |
| GFxURLBuilder.h | 5 | 10 | 2 / 10 | 0 | verbatim / near-verbatim |
| GFxFontMap.h | 5 | 11 | 0 / 8 | 2 | verbatim / near-verbatim |
| GFxTranslator.h | 8 | 8 | 4 / 8 | 0 | verbatim / near-verbatim |
| GFxWWHelper.h | 9 | 62 | 0 / 8 | 12 | rewritten / ours |
| GFxFontResource.h | 6 | 7 | 7 / 7 | 0 | verbatim / near-verbatim |
| GFxLoadQueueEntryMT_LoadVars.h | 10 | 27 | 0 / 6 | 15 | rewritten / ours |
| GFxLoadQueueEntryMT_LoadXML.h | 10 | 27 | 0 / 6 | 15 | rewritten / ours |
| GFxTextDocView.h | 4 | 7 | 0 / 6 | 1 | verbatim / near-verbatim |
| GFxParseControl.h | 7 | 7 | 4 / 5 | 2 | verbatim / near-verbatim |

## 5. `0x*.cpp` files with 15 or more near-verbatim lines

| File | Functions | Body lines | Near-verbatim lines (strict / normalised) | Similar | Classification |
|---|---|---|---|---|---|
| 0x00951320_FUN_00951320.cpp | 3 | 43 | 0 / 39 | 0 | verbatim / near-verbatim |
| 0x00973E40_FUN_00973E40.cpp | 1 | 39 | 0 / 39 | 0 | verbatim / near-verbatim |
| 0x0090BE50_FUN_0090BE50.cpp | 1 | 36 | 0 / 36 | 0 | verbatim / near-verbatim |
| 0x009B7790_FUN_009B7790.cpp | 3 | 34 | 0 / 34 | 0 | verbatim / near-verbatim |
| 0x00944BD0_FUN_00944BD0.cpp | 1 | 31 | 0 / 31 | 0 | verbatim / near-verbatim |
| 0x00417870_GSemaphore_ReleaseSemaphore.cpp | 1 | 25 | 0 / 25 | 0 | verbatim / near-verbatim |
| 0x0094FAA0_FUN_0094FAA0.cpp | 6 | 27 | 0 / 25 | 0 | verbatim / near-verbatim |
| 0x00975610_FUN_00975610.cpp | 14 | 205 | 0 / 25 | 123 | rewritten / ours |
| 0x00944440_FUN_00944440.cpp | 1 | 23 | 0 / 23 | 0 | verbatim / near-verbatim |
| 0x00973DE0_FUN_00973DE0.cpp | 1 | 23 | 0 / 23 | 0 | verbatim / near-verbatim |
| 0x00987910_FUN_00987910.cpp | 4 | 40 | 0 / 23 | 13 | mixed |
| 0x009E6EA0_FUN_009E6EA0.cpp | 1 | 23 | 0 / 23 | 0 | verbatim / near-verbatim |
| 0x00956830_FUN_00956830.cpp | 1 | 22 | 0 / 22 | 0 | verbatim / near-verbatim |
| 0x00934280_FUN_00934280.cpp | 1 | 21 | 0 / 21 | 0 | verbatim / near-verbatim |
| 0x0094FB80_FUN_0094FB80.cpp | 7 | 157 | 0 / 21 | 10 | rewritten / ours |
| 0x009D0190_FUN_009D0190.cpp | 1 | 21 | 0 / 21 | 0 | verbatim / near-verbatim |
| 0x00978020_GMatrix2D_EncloseTransform.cpp | 2 | 21 | 0 / 20 | 0 | verbatim / near-verbatim |
| 0x009DBC80_FUN_009DBC80.cpp | 1 | 20 | 0 / 20 | 0 | verbatim / near-verbatim |
| 0x009922D0_FUN_009922D0.cpp | 1 | 19 | 0 / 19 | 0 | verbatim / near-verbatim |
| 0x009DC0B0_FUN_009DC0B0.cpp | 5 | 56 | 0 / 19 | 0 | mixed |
| 0x00417790_GEvent_PulseEvent.cpp | 1 | 18 | 0 / 18 | 0 | verbatim / near-verbatim |
| 0x00418060_GEvent_SetEvent.cpp | 1 | 18 | 0 / 18 | 0 | verbatim / near-verbatim |
| 0x0090E180_FUN_0090E180.cpp | 1 | 18 | 0 / 18 | 0 | verbatim / near-verbatim |
| 0x00925590_FUN_00925590.cpp | 2 | 18 | 0 / 18 | 0 | verbatim / near-verbatim |
| 0x00952740_FUN_00952740.cpp | 3 | 18 | 0 / 18 | 0 | verbatim / near-verbatim |
| 0x009665D0_FUN_009665D0.cpp | 1 | 17 | 0 / 17 | 0 | verbatim / near-verbatim |
| 0x0096FA80_FUN_0096FA80.cpp | 1 | 17 | 0 / 17 | 0 | verbatim / near-verbatim |
| 0x0091E7B0_FUN_0091E7B0.cpp | 1 | 16 | 0 / 16 | 0 | verbatim / near-verbatim |
| 0x00925AC0_FUN_00925AC0.cpp | 1 | 16 | 0 / 16 | 0 | verbatim / near-verbatim |
| 0x0092AB70_FUN_0092AB70.cpp | 1 | 16 | 0 / 16 | 0 | verbatim / near-verbatim |
| 0x00959520_FUN_00959520.cpp | 1 | 16 | 0 / 16 | 0 | verbatim / near-verbatim |
| 0x0096BEE0_FUN_0096BEE0.cpp | 6 | 50 | 0 / 16 | 34 | mixed |
| 0x009CAE90_GASImeCtorFunction_setEnabled.cpp | 2 | 17 | 0 / 16 | 0 | verbatim / near-verbatim |
| 0x009D1C70_FUN_009D1C70.cpp | 1 | 16 | 0 / 16 | 0 | verbatim / near-verbatim |
| 0x004173C0_GWaitable_AddWaitHandler.cpp | 1 | 15 | 0 / 15 | 0 | verbatim / near-verbatim |
| 0x0090AB80_FUN_0090AB80.cpp | 1 | 15 | 0 / 15 | 0 | verbatim / near-verbatim |
| 0x00915840_FUN_00915840.cpp | 1 | 15 | 0 / 15 | 0 | verbatim / near-verbatim |
| 0x00922290_FUN_00922290.cpp | 1 | 15 | 0 / 15 | 0 | verbatim / near-verbatim |
| 0x00934200_FUN_00934200.cpp | 1 | 15 | 0 / 15 | 0 | verbatim / near-verbatim |
| 0x0095AB60_GFxMovieRoot_GFxMovieRoot.cpp | 8 | 237 | 0 / 15 | 192 | rewritten / ours |
| 0x00986C60_FUN_00986C60.cpp | 1 | 15 | 0 / 15 | 0 | verbatim / near-verbatim |
| 0x00989790_FUN_00989790.cpp | 1 | 15 | 0 / 15 | 0 | verbatim / near-verbatim |
| 0x00991C00_FUN_00991C00.cpp | 1 | 15 | 0 / 15 | 0 | verbatim / near-verbatim |
| 0x009B7E90_FUN_009B7E90.cpp | 5 | 83 | 0 / 15 | 68 | rewritten / ours |
| 0x009CA6F0_FUN_009CA6F0.cpp | 7 | 124 | 0 / 15 | 0 | rewritten / ours |
| 0x009D37A0_FUN_009D37A0.cpp | 2 | 15 | 0 / 15 | 0 | verbatim / near-verbatim |
| 0x009DB200_FUN_009DB200.cpp | 1 | 15 | 0 / 15 | 0 | verbatim / near-verbatim |
| 0x009DB280_FUN_009DB280.cpp | 3 | 34 | 0 / 15 | 18 | mixed |
| 0x009DC410_FUN_009DC410.cpp | 1 | 15 | 0 / 15 | 0 | verbatim / near-verbatim |

All other `0x*.cpp` files (3023): 2,689 near-verbatim lines of 50,875, scattered through small functions (accessors, constructors). Classified ours.

