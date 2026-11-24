#pragma once
// The forward declarations at the top of the SDK's GFxLoader.h, which the loader layer's root headers
// (GFxState.h ... GFxLoader.h) together replace for game code (see GFxLoaderLayer.h).
// windows.h first, then its LoadImage -> LoadImageA rename is removed: GFxImageLoader::LoadImage is the SDK's name
// and every user of the loader layer must see it the same way.
#include <windows.h>
#ifdef LoadImage
#undef LoadImage
#endif
#include "gfx/GTypes.h"
#include "gfx/GRefCount.h"
#include "gfx/GTLTypes.h"

struct GFxMovieInfo;
struct GFxTagInfo;
class GFxSharedState;
class GFxLoader;
class GFxTranslator;
class GFxGradientParams;

struct GFxExporterInfo;
struct GFxImageFileInfo;
class GFxImageCreateInfo;

class GFile;
class GFxMovieDef;
class GFxMovieDataDef;
class GImage;
class GImageInfoBase;
class GRenderer;
class GFxSpecialKeysState;

class GFxRenderConfig;
class GFxRenderStats;
class GFxLog;
class GFxExternalInterface;
class GFxImportVisitor;
class GFxTaskManager;
class GFxFontLib;
class GFxIMEManager;
class GFxMovieView;
