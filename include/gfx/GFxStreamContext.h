#ifndef INC_GFXSTREAMCONTEXT_H
#define INC_GFXSTREAMCONTEXT_H

#include "GTypes.h"

struct GFxStreamContext
{
    const UByte* pData;
    UPInt        DataSize;
    UPInt        CurByteIndex;
    UInt         CurBitIndex;
};

#endif
