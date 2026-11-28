#ifndef INC_TEXT_GFXTEXTHTMLIMAGETAGDESC_H
#define INC_TEXT_GFXTEXTHTMLIMAGETAGDESC_H

#include "../GFxTextLineBuffer.h"
#include "../GFxString.h"

struct GFxTextHTMLImageTagDesc : public GFxTextImageDesc
{
    GFxString Url;
    GFxString Id;
    SInt VSpace, HSpace;
    UInt ParaId;
    enum
    {
        Align_BaseLine,
        Align_Right,
        Align_Left
    };
    UByte Alignment;

    GFxTextHTMLImageTagDesc() : VSpace(0), HSpace(0), ParaId(~0u), Alignment(Align_BaseLine)
    {
    }

    size_t GetHash() const;

    bool operator==(const GFxTextHTMLImageTagDesc &fArg) const
    {
        return Url == fArg.Url && Id == fArg.Id && VSpace == fArg.VSpace && HSpace == fArg.HSpace &&
               ParaId == fArg.ParaId && Alignment == fArg.Alignment;
    }
};

#endif
