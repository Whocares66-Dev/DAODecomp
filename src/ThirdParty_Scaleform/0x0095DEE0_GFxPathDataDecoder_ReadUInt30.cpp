// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxPathDataStorage.h"

// FUNCTION: 0x0095DEE0
template<class ContainerType>
UInt GFxPathDataDecoder<ContainerType>::ReadUInt30(UInt pos, UInt* v) const
{
    UInt t = Data->valueAt(pos);
    switch (t & 3)
    {
    case 0:
        *v = t >> 2;
        return 1;
    case 1:
        *v = (t >> 2) | (UInt(Data->valueAt(pos + 1)) << 6);
        return 2;
    case 2:
        *v = (t >> 2) | (UInt(Data->valueAt(pos + 1)) << 6) | (UInt(Data->valueAt(pos + 2)) << 14);
        return 3;
    default:
        *v = (t >> 2) | (UInt(Data->valueAt(pos + 1)) << 6) | (UInt(Data->valueAt(pos + 2)) << 14) | (UInt(Data->valueAt(pos + 3)) << 22);
        return 4;
    }
}

template UInt GFxPathDataDecoder<GPodBVector<UByte, 12> >::ReadUInt30(UInt pos, UInt* v) const;
