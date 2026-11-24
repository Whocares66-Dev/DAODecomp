#pragma once
#define DAO_GFX_LAYER_DEFER  // GFxState.h must not complete the layer before this class is defined
// GFxProgressHandler: the SDK class as the game has it (loader layer, SR4).
#include "GFxState.h"
#include "GFxLoaderForward.h"
#include "GFxString.h"

class GFxProgressHandler : public GFxState
{
    public:
    GFxProgressHandler() : GFxState(State_ProgressHandler) { }

    struct Info
    {
        GFxString FileUrl;
        UInt BytesLoaded;
        UInt TotalBytes;
        UInt FrameLoading;
        UInt TotalFrames;

        Info(const GFxString& fileUrlArg, UInt bytesLoadedArg, UInt totalBytesArg,
        UInt frameLoadingArg, UInt totalFramesArg)
        : FileUrl(fileUrlArg), BytesLoaded(bytesLoadedArg), TotalBytes(totalBytesArg),
        FrameLoading(frameLoadingArg), TotalFrames(totalFramesArg) {}
    };

    virtual void ProgressUpdate(const Info& info) = 0;

    struct TagInfo
    {
        GFxString FileUrl;
        int TagType;
        int TagOffset;
        int TagLength;
        int TagDataOffset;

        TagInfo(const GFxString& fileUrlArg, int tagTypeArg, int tagOffsetArg, int tagLengthArg, int tagDataOffsetArg)
        : FileUrl(fileUrlArg), TagType(tagTypeArg), TagOffset(tagOffsetArg),
        TagLength(tagLengthArg), TagDataOffset(tagDataOffsetArg) {}
    };

    virtual void LoadTagUpdate(const TagInfo& infoArg) { GUNUSED(infoArg); }
};

// The loader layer is one unit for game code: any of its headers completes the others (GFxLoaderLayer.h).
#ifndef DAO_GFX_LAYER_ACTIVE
#include "GFxLoaderLayer.h"
#endif
