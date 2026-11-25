#pragma once
// GFxExporterInfo: the SDK class as the game has it (loader layer, SR4).
#include "GFxState.h"
#include "GFxLoaderForward.h"
#include "gfx/GFxResource.h"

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

