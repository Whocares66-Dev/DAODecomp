#pragma once
#define DAO_GFX_LAYER_DEFER  // GFxState.h must not complete the layer before this class is defined
// GFxMovieInfo: the SDK class as the game has it (loader layer, SR4).
#include "GFxState.h"
#include "GFxLoaderForward.h"
#include "GFxString.h"

struct GFxMovieInfo
{

    enum SWFFlagConstants
    {
        SWF_Compressed = 0x0001,
        SWF_Stripped = 0x0010,
    };

    UInt Version;
    UInt Flags;
    SInt Width, Height;
    Float FPS;
    UInt FrameCount;
    UInt TagCount;

    UInt16 ExporterVersion;
    UInt32 ExporterFlags;

    void Clear()
    {
        Version = 0;
        Flags = 0;
        Width = Height = 0;
        FrameCount = TagCount = 0;
        FPS = 0.0f;
        ExporterVersion = 0;
        ExporterFlags = 0;
    }

    bool IsStripped() const { return (Flags & SWF_Stripped) != 0; }
    bool IsCompressed() const { return (Flags & SWF_Compressed) != 0; }
};

// The loader layer is one unit for game code: any of its headers completes the others (GFxLoaderLayer.h).
#ifndef DAO_GFX_LAYER_ACTIVE
#include "GFxLoaderLayer.h"
#endif
