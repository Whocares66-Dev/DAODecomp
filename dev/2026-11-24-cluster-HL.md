# Cluster HL: loader layer, one definition per class

- include/GFxLoaderLayer.h and every DAO_GFX_LAYER_* / include-guard trick are gone. The 25 loader-layer root headers are
  plain `#pragma once` headers; GFxLoader.h is the aggregate (GFxSharedState.h pulls GFxLog.h, GFxZlibSupport.h and
  GFxJpegSupport.h at its end for the typed setters, GFxLog.h pulls GFxSharedState.h).
- gfx/GFxLoader.h and gfx/GFxLog.h are one-line includes of the root headers (fewer includer edits than splitting).
  Their older duplicate definitions (GFxState ... GFxLoader, GFxLog) are deleted.
- GFxFileOpener.h no longer includes GFile.h / GSysFile.h (it only needs `class GFile;`): root GFile.h and
  gfx/GFile.h are two definitions of one class (agent HS2's list) and must not meet in one unit. GFxFileOpener.cpp includes them.
- GFxStyles_unit.cpp: GFxImageCreator::CreateImage takes the game's GUI::ImageCreateInfo; the unit's call passes the
  gfx GFxImageCreateInfo through a cast (as GFxMovieImageLoadTask does). Bytes unchanged.
- GASValueProperty.h: its include of the layer header became GFxLoader.h.
- include/GFxSharedStateImpl.h (no includers; a private copy of GFxSharedState, GFileConstants, GLock) deleted.
- Measured: union reach of all changed headers (97 units) vs master: 478 functions, 476 match both before and after, nothing worse.
