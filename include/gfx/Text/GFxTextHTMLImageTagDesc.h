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

#ifdef GFXTEXTHTMLIMAGETAGDESC_OUT_OF_LINE
    GFxTextHTMLImageTagDesc() throw();  // 0x00985990, defined in its own unit
#else
    GFxTextHTMLImageTagDesc() : VSpace(0), HSpace(0),
    ParaId(~0u), Alignment(Align_BaseLine) {}
#endif

    size_t GetHash() const;

    bool operator == (const GFxTextHTMLImageTagDesc& fArg) const
    {
        return Url == fArg.Url && Id == fArg.Id && VSpace == fArg.VSpace &&
        HSpace == fArg.HSpace && ParaId == fArg.ParaId && Alignment == fArg.Alignment;
    }
};

#endif
