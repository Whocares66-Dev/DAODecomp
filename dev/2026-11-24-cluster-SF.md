# Cluster SF: the Scaleform recorded exceptions (2026-11-24)

Off master 34a67ac42 (SR merged). The four recorded exceptions from SG/SR all match, each in the SDK's own source
compiled with the SDK units' flags (no /EHsc). The finding that settles them: the SDK `*_unit.cpp` files carried
`/EHsc`, and the SDK's own text for these functions differed only because of it.

## What matches now

| Address | Function | Where | How |
|---|---|---|---|
| 0x00960270 | GFxFontResource(GFxFont*, GFxResourceBinding*) | GFxFontResource_unit.cpp | the SDK's constructor text, no /EHsc |
| 0x00960330 | GFxFontResource(GFxFont*, const GFxResourceKey&) | GFxFontResource_unit.cpp | same |
| 0x0095E960 | ~GFxFontResource | GFxFontResource_unit.cpp | SDK text |
| 0x0095EA00 | GFxFontResource::GetKey (inline virtual) | GFxFontResource_unit.cpp | named annotation; emitted with the vftable |
| 0x00960310 | GFxFontResource's scalar deleting destructor | GFxFontResource_unit.cpp | named annotation; compiler-made |
| 0x00960450 | GFxFontResource::CreateFontResource | GFxFontResource_unit.cpp | SDK text (was a private-view file) |
| 0x0095EBD0 | GFxFontResource::CreateFontResourceKey | GFxFontResource_unit.cpp | SDK text (was a private-view file) |
| 0x00964BB0 | GFxFontResource::RemoveDisposeHandler | GFxFontResource_unit.cpp | bytes identical; fails only on a callee name (below) |
| 0x0091D2D0 | GFxMovieDataDef constructor | GFxMovieDef_unit.cpp | SDK text, no /EHsc |
| 0x0095DB60 | GFxMorphCharacterDef constructor | 0x0095DB60_FUN_0095DB60.cpp | the SDK's member list and initialisers (garrays, `LastRatio(-1.0f)`, `pMesh(0)`) on the SDK's GFxCharacterDef |
| 0x009CF7F0 | GFxFillStyle::SetLerp | GFxStyles_unit.cpp | SDK text, no /EHsc (was a file with a private GFxGradientData) |

Deleted (their functions now live in the units above): `GFxFontResource.cpp`, `0x00960450_FUN_00960450.cpp`,
`0x0095EBD0_FUN_0095EBD0.cpp`, `0x0091D2D0_FUN_0091D2D0.cpp`, `0x009CF7F0_FUN_009CF7F0.cpp`.

## /EHsc off in all Scaleform unit files

All 27 `src/ThirdParty_Scaleform/*_unit.cpp` files that still carried `/EHsc` were checked with and without it: every
one has the same MATCH set either way (442 functions). They now all carry the SDK flags, so the SDK's own text for the
rest of each unit can be annotated as it is placed (the constructors above matched only without /EHsc).

## Root GFxFontResource.h

Now the SDK's class and layout (pFont +0xC, pTGData +0x10, pBinding +0x14, FontKey +0x18, HandlerArrayFlag +0x20, the
handler union +0x24, LowerCaseTop/UpperCaseTop +0x28/+0x2A), declared over the game's root GFxFont.h, because the
game's GFxFont has 17 vftable slots and gfx/GFxFont.h 16, so the two can't be included together. Its private helper
structs (Listener, Font, ResourceHandle, RefOps...) are gone; its three remaining users (0x0091BFE0, 0x0099FD60,
0x009759F0) call the real constructors and RemoveDisposeHandler, and still match.

## The morph's class chain

The exe's RTTI (vftable 0x00B4CC2C): GFxMorphCharacterDef : GFxShapeCharacterDef : GFxShapeBaseCharacterDef :
GFxCharacterDef : GFxResource. include/gfx's shape layer is an older one (GFxShapeWithStylesDef), so the file declares
the game's GFxShapeBaseCharacterDef / GFxShapeCharacterDef on the SDK's GFxCharacterDef (gfx/GFxCharacterDef.h), with
the overrides the vftable shows (Display, DefPointTestLocal, GetRectBoundsLocal). The private GFxResourceTypeFlags
base, the volatile float and the barrier are gone.

## Left

- 0x0091E620 GFxFontResourceCreator::CreateResource still uses GFxFontResourceCreator.h's private GFxFontResource and
  Font views; the game's GFxFont slots aren't named yet.
- GFxFontCacheManager_unit.cpp's own GFxFontCacheManagerImpl constructor (0x00973FC0) and GetGlyphShape_NoLock
  (0x00975610) don't match the SDK text (score 348 / 634): a newer version in the game. The private-view files stay.
- Name for addr-lib (for checking): 0x009738F0 (GArrayDataBase<?>::Clear) is also
  GTL::garray_base<GFxFontResource::DisposeHandler*>::~garray_base, by RemoveDisposeHandler 0x00964BB0+0xBE.
