// The original translation unit of the object 0x00000000..0xFFFFFFFF (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxPathDataStorage.h"
#include "gfx/GFxFontCompactor.h"

extern const unsigned char g_gfxEdgeTypeBits[16];

// FUNCTION: 0x0095DDF0 GFxPathDataDecoder<GPodBVector<unsigned char,12> >::ReadUInt32fixlen
template UInt GFxPathDataDecoder<GPodBVector<UByte, 12> >::ReadUInt32fixlen(UInt) const;

// FUNCTION: 0x0095DE70
template <class ContainerType> UInt GFxPathDataDecoder<ContainerType>::ReadSInt15(UInt pos, SInt *value) const
{
    SInt first = SByte(Data->valueAt(pos));
    if (!(first & 1))
    {
        *value = first >> 1;
        return 1;
    }
    *value = (SInt(SByte(Data->valueAt(pos + 1))) << 7) | ((first >> 1) & 0x7f);
    return 2;
}

template UInt GFxPathDataDecoder<GPodBVector<UByte, 12> >::ReadSInt15(UInt, SInt *) const;

// FUNCTION: 0x0095DEE0
template <class ContainerType> UInt GFxPathDataDecoder<ContainerType>::ReadUInt30(UInt pos, UInt *v) const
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
        *v = (t >> 2) | (UInt(Data->valueAt(pos + 1)) << 6) | (UInt(Data->valueAt(pos + 2)) << 14) |
             (UInt(Data->valueAt(pos + 3)) << 22);
        return 4;
    }
}

template UInt GFxPathDataDecoder<GPodBVector<UByte, 12> >::ReadUInt30(UInt pos, UInt *v) const;

// FUNCTION: 0x0095E070
template <> UInt GFxPathDataDecoder<GPodVector<UByte> >::ReadUInt30(UInt offset, UInt *result) const
{
    const GPodVector<UByte> &bytes = *Data;
    unsigned char first = bytes[offset];
    switch (first & 3)
    {
    case 0:
        *result = first >> 2;
        return 1;
    case 1:
        *result = (bytes[offset + 1] << 6) | (first >> 2);
        return 2;
    case 2: {
        unsigned upper = (bytes[offset + 2] << 8) | bytes[offset + 1];
        *result = (upper << 6) | (first >> 2);
        return 3;
    }
    default: {
        unsigned upper = (bytes[offset + 3] << 16) | (bytes[offset + 2] << 8) | bytes[offset + 1];
        *result = (upper << 6) | (first >> 2);
        return 4;
    }
    }
}

template <> __forceinline UInt GFxPathDataDecoder<GPodVector<UByte> >::ReadSInt15(UInt offset, SInt *out) const
{
    const SByte *cur = reinterpret_cast<const SByte *>(&(*Data)[offset]);
    SInt low = *cur;
    if (!(low & 1))
    {
        *out = low >> 1;
        return 1;
    }
    *out = (static_cast<SByte>((*Data)[offset + 1]) << 7) | ((low >> 1) & 0x7f);
    return 2;
}

// From src/ThirdParty_Scaleform/0x0095E110_FUN_0095E110.cpp
// FUNCTION: 0x0095E110
template <> void GFxCompactedFont<GPodVector<UByte> >::GlyphReader::NextContour()
{
    if (contours)
    {
        pos += PathDecoder.ReadSInt15(pos, &x);
        pos += PathDecoder.ReadSInt15(pos, &y);

        pos += PathDecoder.ReadUInt30(pos, &edges);
        edgePos = pos;
        inlineEdges = true;
        if (edges & 1)
        {
            edgePos = edges >> 1;
            edgePos += PathDecoder.ReadUInt30(edgePos, &edges);
            inlineEdges = false;
        }
        edges >>= 1;
    }
}

// FUNCTION: 0x0095E1D0
template <class ContainerType> UInt GFxPathDataDecoder<ContainerType>::ReadUInt15(UInt pos, UInt *value) const
{
    UInt first = Data->valueAt(pos);
    if (!(first & 1))
    {
        *value = first >> 1;
        return 1;
    }
    UInt second = Data->valueAt(pos + 1);
    *value = (second << 7) | (first >> 1);
    return 2;
}

template UInt GFxPathDataDecoder<GPodBVector<UByte, 12> >::ReadUInt15(UInt, UInt *) const;

// FUNCTION: 0x0095E230
template <class ContainerType> UInt GFxPathDataDecoder<ContainerType>::ReadRawEdge(UInt pos, UByte *out) const
{
    UByte *begin = out;
    *begin++ = Data->valueAt(pos);
    UInt count = g_gfxEdgeTypeBits[begin[-1] & 15];
    UInt remaining = count;
    ++pos;
    ++out;
    while (remaining > 0)
    {
        *out++ = Data->valueAt(pos++);
        --remaining;
    }
    return count + 1;
}

template UInt GFxPathDataDecoder<GPodBVector<UByte, 12> >::ReadRawEdge(UInt, UByte *) const;

// FUNCTION: 0x0095E2B0
template <> UInt GFxPathDataDecoder<GPodVector<UByte> >::ReadRawEdge(UInt pos, UByte *out) const
{
    unsigned char *begin = out;
    *begin++ = (*Data)[pos];
    unsigned count = g_gfxEdgeTypeBits[begin[-1] & 15];
    ++pos;
    ++out;
    for (unsigned i = 0; i < count; ++i)
    {
        *out++ = (*Data)[pos++];
    }
    return count + 1;
}

// FUNCTION: 0x0095F3D0
template <> UInt GFxPathDataDecoder<GPodBVector<UByte, 12> >::ReadEdge(UInt pos, SInt *out) const
{
    UByte bytes[10];
    UInt length = ReadRawEdge(pos, bytes);
    switch (bytes[0] & 15)
    {
    case 0:
        out[0] = 0;
        out[1] = ((SByte)bytes[1] << 4) | (bytes[0] >> 4);
        break;
    case 1:
        out[0] = 0;
        out[1] = (((SByte)bytes[2] << 8) | bytes[1]) << 4 | (bytes[0] >> 4);
        break;
    case 2:
        out[0] = 1;
        out[1] = ((SByte)bytes[1] << 4) | (bytes[0] >> 4);
        break;
    case 3:
        out[0] = 1;
        out[1] = (((SByte)bytes[2] << 8) | bytes[1]) << 4 | (bytes[0] >> 4);
        break;
    case 4:
        out[0] = 2;
        out[1] = ((SByte)(bytes[1] << 6) | (bytes[0] >> 2)) >> 2;
        out[2] = (SByte)bytes[1] >> 2;
        break;
    case 5:
        out[0] = 2;
        out[1] = ((SByte)(bytes[1] << 2) << 2) | (bytes[0] >> 4);
        out[2] = (bytes[1] >> 6) | ((SByte)bytes[2] << 2);
        break;
    case 6:
        out[0] = 2;
        out[1] = (((SByte)(bytes[2] << 6) << 2) | bytes[1]) << 4 | (bytes[0] >> 4);
        out[2] = (bytes[2] >> 2) | ((SByte)bytes[3] << 6);
        break;
    case 7:
        out[1] = (((SByte)(bytes[2] << 2) << 6) | bytes[1]) << 4 | (bytes[0] >> 4);
        out[0] = 2;
        out[2] = ((((SByte)bytes[4] << 8) | bytes[3]) << 2) | (bytes[2] >> 6);
        break;
    case 8:
        out[1] = ((SByte)(bytes[1] << 7) | (bytes[0] >> 1)) >> 3;
        out[2] = (SByte)(bytes[1] << 2) >> 3;
        out[0] = 3;
        out[3] = ((bytes[1] >> 3) | (SByte)(bytes[2] << 5)) >> 3;
        out[4] = (SByte)bytes[2] >> 3;
        break;
    case 9:
        out[1] = ((SByte)(bytes[1] << 5) | (bytes[0] >> 3)) >> 1;
        out[2] = ((bytes[1] >> 2) | (SByte)(bytes[2] << 6)) >> 1;
        out[0] = 3;
        out[3] = ((bytes[2] >> 1) | (SByte)(bytes[3] << 7)) >> 1;
        out[4] = (SByte)bytes[3] >> 1;
        break;
    case 10:
        out[0] = 3;
        out[1] = ((SByte)(bytes[1] << 3) << 1) | (bytes[0] >> 4);
        out[2] = ((SByte)(bytes[2] << 2) << 1) | (bytes[1] >> 5);
        out[3] = ((SByte)(bytes[3] << 1) << 1) | (bytes[2] >> 6);
        out[4] = (bytes[3] >> 7) | ((SByte)bytes[4] << 1);
        break;
    case 11:
        out[0] = 3;
        out[1] = ((SByte)(bytes[1] << 1) << 3) | (bytes[0] >> 4);
        out[2] = (((SByte)(bytes[3] << 6) << 2) | bytes[2]) << 1 | (bytes[1] >> 7);
        out[3] = ((SByte)(bytes[4] << 3) << 3) | (bytes[3] >> 2);
        out[4] = (bytes[4] >> 5) | ((SByte)bytes[5] << 3);
        break;
    case 12:
        out[0] = 3;
        out[1] = (((SByte)(bytes[2] << 7) << 1) | bytes[1]) << 4 | (bytes[0] >> 4);
        out[2] = ((SByte)(bytes[3] << 2) << 5) | (bytes[2] >> 1);
        out[3] = (((SByte)(bytes[5] << 5) << 3) | bytes[4]) << 2 | (bytes[3] >> 6);
        out[4] = (bytes[5] >> 3) | ((SByte)bytes[6] << 5);
        break;
    case 13:
        out[0] = 3;
        out[1] = (((SByte)(bytes[2] << 5) << 3) | bytes[1]) << 4 | (bytes[0] >> 4);
        out[2] = (((SByte)(bytes[4] << 6) << 2) | bytes[3]) << 5 | (bytes[2] >> 3);
        out[3] = (((SByte)(bytes[6] << 7) << 1) | bytes[5]) << 6 | (bytes[4] >> 2);
        out[4] = (bytes[6] >> 1) | ((SByte)bytes[7] << 7);
        break;
    case 14:
        out[0] = 3;
        out[1] = (((SByte)(bytes[2] << 3) << 5) | bytes[1]) << 4 | (bytes[0] >> 4);
        out[2] = (((SByte)(bytes[4] << 2) << 6) | bytes[3]) << 3 | (bytes[2] >> 5);
        out[3] = (((SByte)(bytes[6] << 1) << 7) | bytes[5]) << 2 | (bytes[4] >> 6);
        out[4] = ((((SByte)bytes[8] << 8) | bytes[7]) << 1) | (bytes[6] >> 7);
        break;
    case 15:
        out[0] = 3;
        out[1] = (((SByte)(bytes[2] << 1) << 7) | bytes[1]) << 4 | (bytes[0] >> 4);
        out[2] = (((((SByte)(bytes[5] << 6) << 2) | bytes[4]) << 8) | bytes[3]) << 1 | (bytes[2] >> 7);
        out[3] = (((SByte)(bytes[7] << 3) << 5) | bytes[6]) << 6 | (bytes[5] >> 2);
        out[4] = ((((SByte)bytes[9] << 8) | bytes[8]) << 3) | (bytes[7] >> 5);
        break;
    }
    return length;
}

// FUNCTION: 0x0095F9A0
template <> UInt GFxPathDataDecoder<GPodVector<UByte> >::ReadEdge(UInt pos, SInt *out) const
{
    UByte bytes[11];
    UInt length = ReadRawEdge(pos, bytes);
    switch (bytes[0] & 15)
    {
    case 0:
        out[0] = 0;
        out[1] = ((SByte)bytes[1] << 4) | (bytes[0] >> 4);
        break;
    case 1:
        out[0] = 0;
        out[1] = (((SByte)bytes[2] << 8) | bytes[1]) << 4 | (bytes[0] >> 4);
        break;
    case 2:
        out[0] = 1;
        out[1] = ((SByte)bytes[1] << 4) | (bytes[0] >> 4);
        break;
    case 3:
        out[0] = 1;
        out[1] = (((SByte)bytes[2] << 8) | bytes[1]) << 4 | (bytes[0] >> 4);
        break;
    case 4:
        out[0] = 2;
        out[1] = ((SByte)(bytes[1] << 6) | (bytes[0] >> 2)) >> 2;
        out[2] = (SByte)bytes[1] >> 2;
        break;
    case 5:
        out[0] = 2;
        out[1] = ((SByte)(bytes[1] << 2) << 2) | (bytes[0] >> 4);
        out[2] = (bytes[1] >> 6) | ((SByte)bytes[2] << 2);
        break;
    case 6:
        out[0] = 2;
        out[1] = (((SByte)(bytes[2] << 6) << 2) | bytes[1]) << 4 | (bytes[0] >> 4);
        out[2] = (bytes[2] >> 2) | ((SByte)bytes[3] << 6);
        break;
    case 7:
        out[1] = (((SByte)(bytes[2] << 2) << 6) | bytes[1]) << 4 | (bytes[0] >> 4);
        out[0] = 2;
        out[2] = (((SByte)bytes[4] << 8) | bytes[3]) << 2 | (bytes[2] >> 6);
        break;
    case 8:
        out[1] = ((SByte)(bytes[1] << 7) | (bytes[0] >> 1)) >> 3;
        out[2] = (SByte)(bytes[1] << 2) >> 3;
        out[0] = 3;
        out[3] = ((bytes[1] >> 3) | (SByte)(bytes[2] << 5)) >> 3;
        static_cast<volatile SInt *>(out)[4] = (SByte)bytes[2] >> 3;
        break;
    case 9:
        out[1] = ((SByte)(bytes[1] << 5) | (bytes[0] >> 3)) >> 1;
        out[2] = ((bytes[1] >> 2) | (SByte)(bytes[2] << 6)) >> 1;
        out[0] = 3;
        out[3] = ((bytes[2] >> 1) | (SByte)(bytes[3] << 7)) >> 1;
        static_cast<volatile SInt *>(out)[4] = (SByte)bytes[3] >> 1;
        break;
    case 10:
        out[1] = ((SByte)(bytes[1] << 3) << 1) | (bytes[0] >> 4);
        out[2] = ((SByte)(bytes[2] << 2) << 1) | (bytes[1] >> 5);
        out[3] = ((SByte)(bytes[3] << 1) << 1) | (bytes[2] >> 6);
        out[0] = 3;
        static_cast<volatile SInt *>(out)[4] = (bytes[3] >> 7) | ((SByte)bytes[4] << 1);
        break;
    case 11:
        out[1] = ((SByte)(bytes[1] << 1) << 3) | (bytes[0] >> 4);
        out[2] = (((SByte)(bytes[3] << 6) << 2) | bytes[2]) << 1 | (bytes[1] >> 7);
        out[3] = ((SByte)(bytes[4] << 3) << 3) | (bytes[3] >> 2);
        out[0] = 3;
        out[4] = (bytes[4] >> 5) | ((SByte)bytes[5] << 3);
        break;
    case 12:
        out[1] = (((SByte)(bytes[2] << 7) << 1) | bytes[1]) << 4 | (bytes[0] >> 4);
        out[2] = ((SByte)(bytes[3] << 2) << 5) | (bytes[2] >> 1);
        out[3] = (((SByte)(bytes[5] << 5) << 3) | bytes[4]) << 2 | (bytes[3] >> 6);
        out[0] = 3;
        static_cast<volatile SInt *>(out)[4] = (bytes[5] >> 3) | ((SByte)bytes[6] << 5);
        break;
    case 13:
        out[1] = (((SByte)(bytes[2] << 5) << 3) | bytes[1]) << 4 | (bytes[0] >> 4);
        out[2] = (((SByte)(bytes[4] << 6) << 2) | bytes[3]) << 5 | (bytes[2] >> 3);
        out[3] = (((SByte)(bytes[6] << 7) << 1) | bytes[5]) << 6 | (bytes[4] >> 2);
        out[0] = 3;
        static_cast<volatile SInt *>(out)[4] = (bytes[6] >> 1) | ((SByte)bytes[7] << 7);
        break;
    case 14:
        out[0] = 3;
        out[1] = (((SByte)(bytes[2] << 3) << 5) | bytes[1]) << 4 | (bytes[0] >> 4);
        out[2] = (((SByte)(bytes[4] << 2) << 6) | bytes[3]) << 3 | (bytes[2] >> 5);
        out[3] = (((SByte)(bytes[6] << 1) << 7) | bytes[5]) << 2 | (bytes[4] >> 6);
        static_cast<volatile SInt *>(out)[4] = ((((SByte)bytes[8] << 8) | bytes[7]) << 1) | (bytes[6] >> 7);
        break;
    case 15:
        out[1] = (((SByte)(bytes[2] << 1) << 7) | bytes[1]) << 4 | (bytes[0] >> 4);
        out[2] = ((((SByte)(bytes[5] << 6) << 2) | bytes[4]) << 8 | bytes[3]) << 1 | (bytes[2] >> 7);
        out[3] = (((SByte)(bytes[7] << 3) << 5) | bytes[6]) << 6 | (bytes[5] >> 2);
        out[0] = 3;
        static_cast<volatile SInt *>(out)[4] = ((((SByte)bytes[9] << 8) | bytes[8]) << 3) | (bytes[7] >> 5);
        break;
    }
    return length;
}
