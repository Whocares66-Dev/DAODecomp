#ifndef INC_GFXPATHDATASTORAGE_H
#define INC_GFXPATHDATASTORAGE_H

#include "gfx/GTypes.h"
#include "gfx/GContainers.h"

template <class ContainerType> class GFxPathDataEncoder
{
  public:
    ContainerType *Data;

    // Out of line (every instantiation folds to 0x008C9290: store the pointer).
    GFxPathDataEncoder(ContainerType &data);
    GFxPathDataEncoder() : Data(0)
    {
    }

    UInt GetSize() const
    {
        return Data->size();
    }
    void CutAt(UInt pos)
    {
        Data->cutAt(pos);
    }

    void WriteChar(char v)
    {
        Data->add(UByte(v));
    }
    void WriteUInt16fixlen(UInt v);   // 0x009D8860 (paged)
    void WriteSInt16fixlen(SInt v);   // 0x009D89B0 (paged)
    void WriteUInt32fixlen(UInt32 v); // 0x009D88D0 (paged)
    UInt WriteUInt15(UInt v);
    UInt WriteUInt30(UInt v);
    UInt WriteSInt30(SInt v);
    UInt WriteHLine(SInt x);
    UInt WriteVLine(SInt y);
    UInt WriteLine(SInt x, SInt y);
    UInt WriteQuad(SInt cx, SInt cy, SInt ax, SInt ay);
    void UpdateUInt32Fixlen(UInt pos, UInt32 v);
};

template <class ContainerType> class GFxPathDataDecoder
{
  public:
    const ContainerType *Data;

    // Out of line (all instantiations fold to 0x008C9290: store the pointer).
    GFxPathDataDecoder(const ContainerType &data);

    // 0x0095DDF0 (paged); inlined for the contiguous container (0x009613D0).
    UInt ReadUInt32fixlen(UInt pos) const
    {
        UInt p1 = pos + 1;
        UInt p2 = pos + 2;
        UInt p3 = pos + 3;
        UInt result = (*Data)[p3];
        result = (result << 8) | (*Data)[p2];
        result = (result << 8) | (*Data)[p1];
        return (result << 8) | (*Data)[pos];
    }
    UInt ReadSInt15(UInt pos, SInt *value) const;   // 0x0095DE70 (paged)
    UInt ReadUInt15(UInt pos, UInt *value) const;   // 0x0095E1D0 (paged)
    UInt ReadRawEdge(UInt pos, UByte *bytes) const; // 0x0095E230 (paged)
    UInt ReadEdge(UInt pos, SInt *edge) const;      // 0x0095F3D0 (paged)
    UInt ReadUInt30(UInt pos, UInt *v) const;       // 0x0095DEE0 (paged)

    UInt ReadUInt16fixlen(UInt pos) const
    {
        return (*Data)[pos] | ((*Data)[pos + 1] << 8);
    }

    SInt ReadSInt16fixlen(UInt pos) const
    {
        return SInt16(ReadUInt16fixlen(pos));
    }
};

template <class ContainerType> GFxPathDataEncoder<ContainerType>::GFxPathDataEncoder(ContainerType &data) : Data(&data)
{
}

template <class ContainerType> void GFxPathDataEncoder<ContainerType>::UpdateUInt32Fixlen(UInt pos, UInt32 v)
{
    (*Data)[pos] = UByte(v);
    (*Data)[pos + 1] = UByte(v >> 8);
    (*Data)[pos + 2] = UByte(v >> 16);
    (*Data)[pos + 3] = UByte(v >> 24);
}

template <class ContainerType> void GFxPathDataEncoder<ContainerType>::WriteUInt16fixlen(UInt value)
{
    Data->add(UByte(value));
    Data->add(UByte(value >> 8));
}

template <class ContainerType> void GFxPathDataEncoder<ContainerType>::WriteUInt32fixlen(UInt32 value)
{
    Data->add(UByte(value));
    Data->add(UByte(value >> 8));
    Data->add(UByte(value >> 16));
    Data->add(UByte(value >> 24));
}

template <class ContainerType> void GFxPathDataEncoder<ContainerType>::WriteSInt16fixlen(SInt value)
{
    Data->add(UByte(value));
    Data->add(UByte(value >> 8));
}

template <class ContainerType> UInt GFxPathDataEncoder<ContainerType>::WriteUInt15(UInt value)
{
    if (value <= 0x7f)
    {
        Data->add(UByte(value << 1));
        return 1;
    }
    Data->add(UByte((value << 1) | 1));
    Data->add(UByte(value >> 7));
    return 2;
}

template <class ContainerType> UInt GFxPathDataEncoder<ContainerType>::WriteUInt30(UInt value)
{
    if (value <= 0x3f)
    {
        Data->add(UByte(value << 2));
        return 1;
    }
    if (value <= 0x3fff)
    {
        Data->add(UByte((value << 2) | 1));
        Data->add(UByte(value >> 6));
        return 2;
    }
    if (value <= 0x3fffff)
    {
        Data->push_back(UByte((value << 2) | 2));
        Data->push_back(UByte(value >> 6));
        Data->push_back(UByte(value >> 14));
        return 3;
    }
    Data->push_back(UByte((value << 2) | 3));
    Data->push_back(UByte(value >> 6));
    Data->push_back(UByte(value >> 14));
    Data->push_back(UByte(value >> 22));
    return 4;
}

template <class ContainerType> UInt GFxPathDataEncoder<ContainerType>::WriteSInt30(SInt value)
{
    if (UInt(value) + 64 <= 127)
    {
        Data->add(UByte(UInt(value) << 1));
        return 1;
    }
    Data->add(UByte((UInt(value) << 1) | 1));
    Data->add(UByte(value >> 7));
    return 2;
}

template <class ContainerType> UInt GFxPathDataEncoder<ContainerType>::WriteHLine(SInt value)
{
    if (UInt(value) + 0x800 <= 0xfff)
    {
        Data->add(UByte((UInt(value) << 4) | 0));
        Data->add(UByte(value >> 4));
        return 2;
    }
    Data->add(UByte((UInt(value) << 4) | 1));
    Data->add(UByte(value >> 4));
    Data->add(UByte(value >> 12));
    return 3;
}

template <class ContainerType> UInt GFxPathDataEncoder<ContainerType>::WriteVLine(SInt value)
{
    if (UInt(value) + 0x800 <= 0xfff)
    {
        Data->add(UByte((UInt(value) << 4) | 2));
        Data->add(UByte(value >> 4));
        return 2;
    }
    Data->add(UByte((UInt(value) << 4) | 3));
    Data->add(UByte(value >> 4));
    Data->add(UByte(value >> 12));
    return 3;
}

template <class ContainerType> UInt GFxPathDataEncoder<ContainerType>::WriteLine(SInt x, SInt y)
{
    if (UInt(x) + 32 <= 63 && UInt(y) + 32 <= 63)
    {
        Data->push_back(UByte((UInt(x) << 4) | 4));
        Data->push_back(UByte(((x >> 4) & 3) | (UInt(y) << 2)));
        return 2;
    }
    if (UInt(x) + 512 <= 1023 && UInt(y) + 512 <= 1023)
    {
        Data->push_back(UByte((UInt(x) << 4) | 5));
        Data->push_back(UByte(((x >> 4) & 63) | (UInt(y) << 6)));
        Data->push_back(UByte(y >> 2));
        return 3;
    }
    if (UInt(x) + 8192 <= 16383 && UInt(y) + 8192 <= 16383)
    {
        Data->push_back(UByte((UInt(x) << 4) | 6));
        Data->push_back(UByte(x >> 4));
        Data->push_back(UByte(((x >> 12) & 3) | (UInt(y) << 2)));
        Data->push_back(UByte(y >> 6));
        return 4;
    }
    Data->add(UByte((UInt(x) << 4) | 7));
    Data->add(UByte(x >> 4));
    Data->add(UByte(((x >> 12) & 63) | (UInt(y) << 6)));
    Data->add(UByte(y >> 2));
    Data->add(UByte(y >> 10));
    return 5;
}

template <class ContainerType> UInt GFxPathDataEncoder<ContainerType>::WriteQuad(SInt cx, SInt cy, SInt ax, SInt ay)
{
    SInt minV = cx, maxV = cx;
    if (cy < minV)
        minV = cy;
    if (cy > maxV)
        maxV = cy;
    if (ax < minV)
        minV = ax;
    if (ax > maxV)
        maxV = ax;
    if (ay < minV)
        minV = ay;
    if (ay > maxV)
        maxV = ay;

    if (minV >= -16 && maxV <= 15)
    {
        Data->add(UByte(8 | (cx << 4)));
        Data->add(UByte(((((cx >> 4) & 1) | (cy << 1)) & 63) | (ax << 6)));
        Data->add(UByte(((ax >> 2) & 7) | (ay << 3)));
        return 3;
    }
    if (minV >= -64 && maxV <= 63)
    {
        Data->add(UByte(9 | (cx << 4)));
        Data->add(UByte(((cx >> 4) & 7) | (cy << 3)));
        Data->add(UByte(((cy >> 5) & 3) | (ax << 2)));
        Data->add(UByte(((ax >> 6) & 1) | (ay << 1)));
        return 4;
    }
    if (minV >= -256 && maxV <= 255)
    {
        Data->add(UByte(10 | (cx << 4)));
        Data->add(UByte(((cx >> 4) & 31) | (cy << 5)));
        Data->add(UByte(((cy >> 3) & 63) | (ax << 6)));
        Data->add(UByte(((ax >> 2) & 127) | (ay << 7)));
        Data->add(UByte(ay >> 1));
        return 5;
    }
    if (minV >= -1024 && maxV <= 1023)
    {
        Data->add(UByte(11 | (cx << 4)));
        Data->add(UByte(((cx >> 4) & 127) | (cy << 7)));
        Data->add(UByte(cy >> 1));
        Data->add(UByte(((cy >> 9) & 3) | (ax << 2)));
        Data->add(UByte(((ax >> 6) & 31) | (ay << 5)));
        Data->add(UByte(ay >> 3));
        return 6;
    }
    if (minV >= -4096 && maxV <= 4095)
    {
        Data->add(UByte(12 | (cx << 4)));
        Data->add(UByte(cx >> 4));
        Data->add(UByte(((cx >> 12) & 1) | (cy << 1)));
        Data->add(UByte(((cy >> 7) & 63) | (ax << 6)));
        Data->add(UByte(ax >> 2));
        Data->add(UByte(((ax >> 10) & 7) | (ay << 3)));
        Data->add(UByte(ay >> 5));
        return 7;
    }
    if (minV >= -16384 && maxV <= 16383)
    {
        Data->add(UByte(13 | (cx << 4)));
        Data->add(UByte(cx >> 4));
        Data->add(UByte(((cx >> 12) & 7) | (cy << 3)));
        Data->add(UByte(cy >> 5));
        Data->add(UByte(((cy >> 13) & 3) | (ax << 2)));
        Data->add(UByte(ax >> 6));
        Data->add(UByte(((ax >> 14) & 1) | (ay << 1)));
        Data->add(UByte(ay >> 7));
        return 8;
    }
    if (minV >= -65536 && maxV <= 65535)
    {
        Data->add(UByte(14 | (cx << 4)));
        Data->add(UByte(cx >> 4));
        Data->add(UByte(((cx >> 12) & 31) | (cy << 5)));
        Data->add(UByte(cy >> 3));
        Data->add(UByte(((cy >> 11) & 63) | (ax << 6)));
        Data->add(UByte(ax >> 2));
        Data->add(UByte(((ax >> 10) & 127) | (ay << 7)));
        Data->add(UByte(ay >> 1));
        Data->add(UByte(ay >> 9));
        return 9;
    }
    Data->add(UByte(15 | (cx << 4)));
    Data->add(UByte(cx >> 4));
    Data->add(UByte(((cx >> 12) & 127) | (cy << 7)));
    Data->add(UByte(cy >> 1));
    Data->add(UByte(cy >> 9));
    Data->add(UByte(((cy >> 17) & 3) | (ax << 2)));
    Data->add(UByte(ax >> 6));
    Data->add(UByte(((ax >> 14) & 31) | (ay << 5)));
    Data->add(UByte(ay >> 3));
    Data->add(UByte(ay >> 11));
    return 10;
}

template <class ContainerType>
GFxPathDataDecoder<ContainerType>::GFxPathDataDecoder(const ContainerType &data) : Data(&data)
{
}

template <class ContainerType> UInt GFxPathDataDecoder<ContainerType>::ReadUInt30(UInt pos, UInt *v) const
{
    UInt t = (*Data)[pos];
    switch (t & 3)
    {
    case 0:
        *v = t >> 2;
        return 1;
    case 1:
        *v = (t >> 2) | (UInt((*Data)[pos + 1]) << 6);
        return 2;
    case 2:
        *v = (t >> 2) | (UInt((*Data)[pos + 1]) << 6) | (UInt((*Data)[pos + 2]) << 14);
        return 3;
    default:
        *v = (t >> 2) | (UInt((*Data)[pos + 1]) << 6) | (UInt((*Data)[pos + 2]) << 14) | (UInt((*Data)[pos + 3]) << 22);
        return 4;
    }
}

template <class ContainerType> inline UInt GFxPathDataDecoder<ContainerType>::ReadSInt15(UInt offset, SInt *out) const
{
    SInt low = SByte((*Data)[offset]);
    if (!(low & 1))
    {
        *out = low >> 1;
        return 1;
    }
    *out = (SByte((*Data)[offset + 1]) << 7) | ((low >> 1) & 0x7f);
    return 2;
}

template <class ContainerType> inline UInt GFxPathDataDecoder<ContainerType>::ReadUInt15(UInt pos, UInt *value) const
{
    UInt first = (*Data)[pos];
    if (!(first & 1))
    {
        *value = first >> 1;
        return 1;
    }
    *value = ((*Data)[pos + 1] << 7) | (first >> 1);
    return 2;
}

static const UByte g_gfxEdgeTypeBits[16] = {1, 2, 1, 2, 1, 2, 3, 4, 2, 3, 4, 5, 6, 7, 8, 9};

template <class ContainerType> UInt GFxPathDataDecoder<ContainerType>::ReadRawEdge(UInt pos, UByte *out) const
{
    UByte *begin = out;
    *begin++ = (*Data)[pos];
    UInt count = g_gfxEdgeTypeBits[begin[-1] & 15];
    ++pos;
    ++out;
    for (UInt i = 0; i < count; ++i)
        *out++ = (*Data)[pos++];
    return count + 1;
}

template <class ContainerType> UInt GFxPathDataDecoder<ContainerType>::ReadEdge(UInt pos, SInt *out) const
{
    UByte bytes[10];
    UInt length = ReadRawEdge(pos, bytes);
    switch (bytes[0] & 15)
    {
    case 0:
        out[0] = 0;
        out[1] = (SByte(bytes[1]) << 4) | (bytes[0] >> 4);
        break;
    case 1:
        out[0] = 0;
        out[1] = ((SByte(bytes[2]) << 8) | bytes[1]) << 4 | (bytes[0] >> 4);
        break;
    case 2:
        out[0] = 1;
        out[1] = (SByte(bytes[1]) << 4) | (bytes[0] >> 4);
        break;
    case 3:
        out[0] = 1;
        out[1] = ((SByte(bytes[2]) << 8) | bytes[1]) << 4 | (bytes[0] >> 4);
        break;
    case 4:
        out[0] = 2;
        out[1] = (SByte(bytes[1] << 6) | (bytes[0] >> 2)) >> 2;
        out[2] = SByte(bytes[1]) >> 2;
        break;
    case 5:
        out[0] = 2;
        out[1] = (SByte(bytes[1] << 2) << 2) | (bytes[0] >> 4);
        out[2] = (bytes[1] >> 6) | (SByte(bytes[2]) << 2);
        break;
    case 6:
        out[0] = 2;
        out[1] = ((SByte(bytes[2] << 6) << 2) | bytes[1]) << 4 | (bytes[0] >> 4);
        out[2] = (bytes[2] >> 2) | (SByte(bytes[3]) << 6);
        break;
    case 7:
        out[1] = ((SByte(bytes[2] << 2) << 6) | bytes[1]) << 4 | (bytes[0] >> 4);
        out[0] = 2;
        out[2] = (((SByte(bytes[4]) << 8) | bytes[3]) << 2) | (bytes[2] >> 6);
        break;
    case 8:
        out[1] = (SByte(bytes[1] << 7) | (bytes[0] >> 1)) >> 3;
        out[2] = SByte(bytes[1] << 2) >> 3;
        out[0] = 3;
        out[3] = ((bytes[1] >> 3) | SByte(bytes[2] << 5)) >> 3;
        out[4] = SByte(bytes[2]) >> 3;
        break;
    case 9:
        out[1] = (SByte(bytes[1] << 5) | (bytes[0] >> 3)) >> 1;
        out[2] = ((bytes[1] >> 2) | SByte(bytes[2] << 6)) >> 1;
        out[0] = 3;
        out[3] = ((bytes[2] >> 1) | SByte(bytes[3] << 7)) >> 1;
        out[4] = SByte(bytes[3]) >> 1;
        break;
    case 10:
        out[0] = 3;
        out[1] = (SByte(bytes[1] << 3) << 1) | (bytes[0] >> 4);
        out[2] = (SByte(bytes[2] << 2) << 1) | (bytes[1] >> 5);
        out[3] = (SByte(bytes[3] << 1) << 1) | (bytes[2] >> 6);
        out[4] = (bytes[3] >> 7) | (SByte(bytes[4]) << 1);
        break;
    case 11:
        out[0] = 3;
        out[1] = (SByte(bytes[1] << 1) << 3) | (bytes[0] >> 4);
        out[2] = ((SByte(bytes[3] << 6) << 2) | bytes[2]) << 1 | (bytes[1] >> 7);
        out[3] = (SByte(bytes[4] << 3) << 3) | (bytes[3] >> 2);
        out[4] = (bytes[4] >> 5) | (SByte(bytes[5]) << 3);
        break;
    case 12:
        out[0] = 3;
        out[1] = ((SByte(bytes[2] << 7) << 1) | bytes[1]) << 4 | (bytes[0] >> 4);
        out[2] = (SByte(bytes[3] << 2) << 5) | (bytes[2] >> 1);
        out[3] = ((SByte(bytes[5] << 5) << 3) | bytes[4]) << 2 | (bytes[3] >> 6);
        out[4] = (bytes[5] >> 3) | (SByte(bytes[6]) << 5);
        break;
    case 13:
        out[0] = 3;
        out[1] = ((SByte(bytes[2] << 5) << 3) | bytes[1]) << 4 | (bytes[0] >> 4);
        out[2] = ((SByte(bytes[4] << 6) << 2) | bytes[3]) << 5 | (bytes[2] >> 3);
        out[3] = ((SByte(bytes[6] << 7) << 1) | bytes[5]) << 6 | (bytes[4] >> 2);
        out[4] = (bytes[6] >> 1) | (SByte(bytes[7]) << 7);
        break;
    case 14:
        out[0] = 3;
        out[1] = ((SByte(bytes[2] << 3) << 5) | bytes[1]) << 4 | (bytes[0] >> 4);
        out[2] = ((SByte(bytes[4] << 2) << 6) | bytes[3]) << 3 | (bytes[2] >> 5);
        out[3] = ((SByte(bytes[6] << 1) << 7) | bytes[5]) << 2 | (bytes[4] >> 6);
        out[4] = (((SByte(bytes[8]) << 8) | bytes[7]) << 1) | (bytes[6] >> 7);
        break;
    case 15:
        out[0] = 3;
        out[1] = ((SByte(bytes[2] << 1) << 7) | bytes[1]) << 4 | (bytes[0] >> 4);
        out[2] = ((((SByte(bytes[5] << 6) << 2) | bytes[4]) << 8) | bytes[3]) << 1 | (bytes[2] >> 7);
        out[3] = ((SByte(bytes[7] << 3) << 5) | bytes[6]) << 6 | (bytes[5] >> 2);
        out[4] = (((SByte(bytes[9]) << 8) | bytes[8]) << 3) | (bytes[7] >> 5);
        break;
    }
    return length;
}

#endif
