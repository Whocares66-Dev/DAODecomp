#ifndef INC_GFXSTREAMCONTEXT_H
#define INC_GFXSTREAMCONTEXT_H

#include "GTypes.h"

struct GFxStreamContext
{
    const UByte *pData;
    UPInt DataSize;
    UPInt CurByteIndex;
    UInt CurBitIndex;

    GINLINE UInt ReadUInt1()
    {
        UInt v = pData[CurByteIndex] & (1 << (7 - CurBitIndex));
        if (++CurBitIndex >= 8)
        {
            CurBitIndex = 0;
            ++CurByteIndex;
        }
        return v;
    }

    GINLINE UInt ReadUInt4()
    {
        UInt v;
        switch (CurBitIndex)
        {
        case 0:
            v = pData[CurByteIndex] >> 4;
            CurBitIndex = 4;
            break;
        case 1:
            v = (pData[CurByteIndex] >> 3) & 0xF;
            CurBitIndex = 5;
            break;
        case 2:
            v = (pData[CurByteIndex] >> 2) & 0xF;
            CurBitIndex = 6;
            break;
        case 3:
            v = (pData[CurByteIndex] >> 1) & 0xF;
            CurBitIndex = 7;
            break;
        case 4:
            v = pData[CurByteIndex] & 0xF;
            CurBitIndex = 0;
            ++CurByteIndex;
            break;
        case 5:
            v = ((pData[CurByteIndex] & 0x7) << 1) | (pData[CurByteIndex + 1] >> 7);
            CurBitIndex = 1;
            ++CurByteIndex;
            break;
        case 6:
            v = ((pData[CurByteIndex] & 0x3) << 2) | (pData[CurByteIndex + 1] >> 6);
            CurBitIndex = 2;
            ++CurByteIndex;
            break;
        case 7:
            v = ((pData[CurByteIndex] & 0x1) << 3) | (pData[CurByteIndex + 1] >> 5);
            CurBitIndex = 3;
            ++CurByteIndex;
            break;
        default:
            v = 0;
            break;
        }
        return v;
    }

    GINLINE UInt ReadUInt5()
    {
        UInt v;
        switch (CurBitIndex)
        {
        case 0:
            v = pData[CurByteIndex] >> 3;
            CurBitIndex = 5;
            break;
        case 1:
            v = (pData[CurByteIndex] >> 2) & 0x1F;
            CurBitIndex = 6;
            break;
        case 2:
            v = (pData[CurByteIndex] >> 1) & 0x1F;
            CurBitIndex = 7;
            break;
        case 3:
            v = pData[CurByteIndex] & 0x1F;
            CurBitIndex = 0;
            ++CurByteIndex;
            break;
        case 4:
            v = ((pData[CurByteIndex] & 0x0F) << 1) | (pData[CurByteIndex + 1] >> 7);
            CurBitIndex = 1;
            ++CurByteIndex;
            break;
        case 5:
            v = ((pData[CurByteIndex] & 0x07) << 2) | (pData[CurByteIndex + 1] >> 6);
            CurBitIndex = 2;
            ++CurByteIndex;
            break;
        case 6:
            v = ((pData[CurByteIndex] & 0x03) << 3) | (pData[CurByteIndex + 1] >> 5);
            CurBitIndex = 3;
            ++CurByteIndex;
            break;
        case 7:
            v = ((pData[CurByteIndex] & 0x01) << 4) | (pData[CurByteIndex + 1] >> 4);
            CurBitIndex = 4;
            ++CurByteIndex;
            break;
        default:
            v = 0;
            break;
        }
        return v;
    }

    GINLINE void Align()
    {
        if (CurBitIndex != 0)
            ++CurByteIndex;
        CurBitIndex = 0;
    }

    GINLINE UByte ReadU8()
    {
        return pData[CurByteIndex++];
    }

    GINLINE UInt16 ReadU16()
    {
        UInt16 v = ((UInt16)pData[CurByteIndex + 1] << 8) | (UInt16)pData[CurByteIndex];
        CurByteIndex += 2;
        return v;
    }
};

#endif
