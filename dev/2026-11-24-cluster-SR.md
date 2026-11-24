# Cluster SR (2026-11-24): the root GFxResource.h on the SDK's GFxResource

Branch `worktree-agent-a43c2c6f63629153a`, off master d2be53601 (the Scaleform foundation merge).

## What moved

- **Forward to the SDK** (`include/gfx/GFxResource.h`, the same version as the game's for this layer):
  root `GFxResource.h`, `GFxResourceLib.h`, `GFxResourceWeakLib.h`, `GFxResourceLib/ResourceSlot.h`,
  `GFxResourceKey/KeyInterface.h`.
- **The resource library units, rewritten in the SDK's form on the real classes** (all match):
  - GFxResource::Release, GetKey;
  - GFxResourceLib's constructor and destructor;
  - GFxResourceWeakLib's constructor, destructor, PinResource, UnpinResource, RemoveResourceOnRelease and
    BindResourceKey (0x0090BE50);
  - ResourceSlot's constructor, destructor and Resolve (0x0090BC40).

  The hand-rolled hash sets are gone: these use the SDK's GTL `ghash_set`, whose out-of-line members (0x0090B250,
  0x0090B410, 0x0090B500, ...) the game has as instantiations.
- **Root `GFxImageResource.h`:** the SDK class's layout and members (pImageInfo, Key, UseType). The SDK header itself
  is not included: it pulls in the SDK's `GFxLoader.h`, an older loader layer than the game's (see SL in
  `cluster-SG.md`). Its inline members' out-of-line copies (GetWidth 0x00518760, GetHeight 0x00518780, the two
  constructors 0x00913D70 / 0x0091DE90, GetKey 0x00913DD0, GetResourceTypeCode 0x00913E00) are checked by name from
  `GFxImageResource.cpp`, which calls them with inlining off.
- **GImageInfoBase's width and height slots** are named GetWidth/GetHeight (const), as in the SDK.
- **The key interfaces** (gradient, system font, image file, movie data def file, movie def impl) override the SDK's
  KeyInterface slots: GetKeyType, GetHashCode, KeyEquals(KeyHandle, const GFxResourceKey&), GetFileURL. The gradient
  key interface's implicit destructor gives the compiler-made deleting destructor 0x0097AE20 and the atexit
  destructor 0x00AD9220 of its global (0x00C1B7B0); `KeyInterface.cpp`'s hand-written copies are gone.
- **The loader layer (root headers, the game's version):**
  - `GFxSharedState.h` takes GFxFileConstants from the SDK and gains the SDK's typed setters (SetLog,
    SetImageCreator, SetFontPackParams, SetFontCacheManager, SetTextClipboard, SetTextKeyMap). They are declared
    inline there and defined where the state class is complete, as the SDK does for SetLog. GFxLoaderImpl's
    constructor 0x00915840 matches only through them.
  - `GFxLoaderImpl.h` and `GFxLoader.h` drop their own GFxSharedState/GFxFileConstants copies; slot 0 is
    GetSharedImpl. GFxLoader holds its impl and resource lib itself.
  - sizeof(GFxSharedState) is 4 (GFxLoader's destructor reads its impl at +4), so private layouts that assumed 8
    were corrected (0x00913670), as were those that assumed a 1-byte GLock (0x0091AD20, 0x0091BB70).
- **Private resource subclasses** in about 15 units override the real GetKey/GetResourceTypeCode slots instead of
  the old placeholders vfunction2/vf08; callers use GetResourceTypeCode by name.
- **The binding units** (the gradient image resource 0x009D0190, the font resource 0x00960450) use the real
  GFxResourceLib::BindHandle; 0x009D0190 uses the root GFxGradientData (CreateGradientKey 0x009CE2C0,
  CreateGradientImage 0x009CFC60), no private copy.
- SDK units without /EHsc gained the SDK `// FLAGS` line where their bodies needed it (GFxImageResourceCreator,
  GFxMovieImageLoadTask, GFxFontResource, ...).

## Measurement

Whole reach (631 units: every unit reaching a changed header, `../../include/` paths resolved, plus every changed
file), against an export of master d2be53601 checked the same way: master 1338 of 1346 MATCH, branch 1336 of 1346;
no unit fails to compile; 0 class definitions added in src (7 removed).

## Left

- **GFxMovieDataDef constructor 0x0091D2D0 (5) and GFxMorphCharacterDef constructor 0x0095DB60 (8):** after the
  SDK GFxResource constructor's inline stores (vftable, RefCount = 1, pLib = 0), the original saves edi (0x0091D2D0)
  or zeroes edi (0x0095DB60) after the RefCount store; VC8 now schedules it one store earlier. Same bytes otherwise.
  Master matched only by writing the private count and lib pointer through a copy-constructor base and barriers,
  which the real class does not allow. Tried: the timeline def's Id with and without volatile/barrier (17).
- **GFxFontResource constructors 0x00960270 / 0x00960330** (recorded exceptions; 16/16 on master, now 24/19): the
  exe stores pLib, the vftable and pFont = 0 before it loads the argument. The file still has its private GPtr
  views and `GFxFont* volatile` parameter; without the volatile parameter it is 26. It waits on root
  GFxFontResource.h moving to the SDK layout (FontKey as GFxResourceKey, pTGData as a GPtr).
- Root `GFxState.h` and the rest of the loader layer are still settled-from-the-exe root headers (SL).
