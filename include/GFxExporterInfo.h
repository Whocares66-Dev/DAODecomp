#pragma once
#define DAO_GFX_LAYER_DEFER  // GFxState.h must not complete the layer before this class is defined
// GFxExporterInfo: the SDK class as the game has it (loader layer, SR4).
#include "GFxState.h"
#include "GFxLoaderForward.h"

struct GFxExporterInfo
{
    GFxFileConstants::FileFormatType Format;
    const char* pPrefix;
    const char* pSWFName;
    UInt16 Version;

    enum ExportFlagConstants
    {
        EXF_GlyphTexturesExported = 0x01,
        EXF_GradientTexturesExported = 0x02,
        EXF_GlyphsStripped = 0x10,
    };
    UInt ExportFlags;
};

// The loader layer is one unit for game code: any of its headers completes the others (GFxLoaderLayer.h).
#ifndef DAO_GFX_LAYER_ACTIVE
#include "GFxLoaderLayer.h"
#endif
