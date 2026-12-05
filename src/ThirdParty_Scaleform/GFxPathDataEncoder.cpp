// The original translation unit of the object 0x00000000..0xFFFFFFFF (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxPathDataStorage.h"

template __declspec(noinline) void GPodBVector<UByte, 12>::push_back(const UByte &);

typedef GFxPathDataEncoder<GPodBVector<UByte, 12> > FontPathEncoder;

// FUNCTION: 0x009D8820 GPodBVector<unsigned char,12>::add

// FUNCTION: 0x009D8860
template <> void FontPathEncoder::WriteUInt16fixlen(UInt value)
{
    Data->add(static_cast<UByte>(value));
    Data->add(static_cast<UByte>(value >> 8));
}

// FUNCTION: 0x009D88D0
template <> void FontPathEncoder::WriteUInt32fixlen(UInt32 value)
{
    Data->add(static_cast<UByte>(value));
    Data->add(static_cast<UByte>(value >> 8));
    Data->add(static_cast<UByte>(value >> 16));
    Data->add(static_cast<UByte>(value >> 24));
}

// FUNCTION: 0x009D89B0
template <> void FontPathEncoder::WriteSInt16fixlen(SInt value)
{
    Data->add(static_cast<UByte>(value));
    Data->add(static_cast<UByte>(value >> 8));
}

// Writes an unsigned value of up to 15 bits in one or two bytes.
// FUNCTION: 0x009D8A20
template <> UInt FontPathEncoder::WriteUInt15(UInt value)
{
    if (value <= 0x7f)
    {
        Data->add(static_cast<UByte>(value << 1));
        return 1;
    }
    Data->add(static_cast<UByte>((value << 1) | 1));
    Data->add(static_cast<UByte>(value >> 7));
    return 2;
}

// FUNCTION: 0x009D8AD0
template <> UInt FontPathEncoder::WriteUInt30(UInt value)
{
    if (value <= 0x3f)
    {
        Data->add(static_cast<UByte>(value << 2));
        return 1;
    }
    if (value <= 0x3fff)
    {
        Data->add(static_cast<UByte>((value << 2) | 1));
        Data->add(static_cast<UByte>(value >> 6));
        return 2;
    }
    if (value <= 0x3fffff)
    {
        Data->push_back(static_cast<UByte>((value << 2) | 2));
        Data->push_back(static_cast<UByte>(value >> 6));
        Data->push_back(static_cast<UByte>(value >> 14));
        return 3;
    }
    Data->push_back(static_cast<UByte>((value << 2) | 3));
    Data->push_back(static_cast<UByte>(value >> 6));
    Data->push_back(static_cast<UByte>(value >> 14));
    Data->push_back(static_cast<UByte>(value >> 22));
    return 4;
}

// FUNCTION: 0x009D8C50
template <> UInt FontPathEncoder::WriteSInt30(SInt value)
{
    if (static_cast<UInt>(value) + 64 <= 127)
    {
        Data->add(static_cast<UByte>(static_cast<UInt>(value) << 1));
        return 1;
    }
    Data->add(static_cast<UByte>((static_cast<UInt>(value) << 1) | 1));
    Data->add(static_cast<UByte>(value >> 7));
    return 2;
}

// FUNCTION: 0x009D8D00
template <> UInt FontPathEncoder::WriteHLine(SInt value)
{
    if (static_cast<UInt>(value) + 0x800 <= 0xfff)
    {
        Data->add(static_cast<UByte>((static_cast<UInt>(value) << 4) | 0));
        Data->add(static_cast<UByte>(value >> 4));
        return 2;
    }
    Data->add(static_cast<UByte>((static_cast<UInt>(value) << 4) | 1));
    Data->add(static_cast<UByte>(value >> 4));
    Data->add(static_cast<UByte>(value >> 12));
    return 3;
}

// FUNCTION: 0x009D8E20
template <> UInt FontPathEncoder::WriteVLine(SInt value)
{
    if (static_cast<UInt>(value) + 0x800 <= 0xfff)
    {
        Data->add(static_cast<UByte>((static_cast<UInt>(value) << 4) | 2));
        Data->add(static_cast<UByte>(value >> 4));
        return 2;
    }
    Data->add(static_cast<UByte>((static_cast<UInt>(value) << 4) | 3));
    Data->add(static_cast<UByte>(value >> 4));
    Data->add(static_cast<UByte>(value >> 12));
    return 3;
}

// FUNCTION: 0x009D8F50
template <> UInt FontPathEncoder::WriteLine(SInt x, SInt y)
{
    if (static_cast<UInt>(x) + 32 <= 63 && static_cast<UInt>(y) + 32 <= 63)
    {
        Data->push_back(static_cast<UByte>((static_cast<UInt>(x) << 4) | 4));
        Data->push_back(static_cast<UByte>(((x >> 4) & 3) | (static_cast<UInt>(y) << 2)));
        return 2;
    }
    if (static_cast<UInt>(x) + 512 <= 1023 && static_cast<UInt>(y) + 512 <= 1023)
    {
        Data->push_back(static_cast<UByte>((static_cast<UInt>(x) << 4) | 5));
        Data->push_back(static_cast<UByte>(((x >> 4) & 63) | (static_cast<UInt>(y) << 6)));
        Data->push_back(static_cast<UByte>(y >> 2));
        return 3;
    }
    if (static_cast<UInt>(x) + 8192 <= 16383 && static_cast<UInt>(y) + 8192 <= 16383)
    {
        Data->push_back(static_cast<UByte>((static_cast<UInt>(x) << 4) | 6));
        Data->push_back(static_cast<UByte>(x >> 4));
        Data->push_back(static_cast<UByte>(((x >> 12) & 3) | (static_cast<UInt>(y) << 2)));
        Data->push_back(static_cast<UByte>(y >> 6));
        return 4;
    }
    Data->add(static_cast<UByte>((static_cast<UInt>(x) << 4) | 7));
    Data->add(static_cast<UByte>(x >> 4));
    Data->add(static_cast<UByte>(((x >> 12) & 63) | (static_cast<UInt>(y) << 6)));
    Data->add(static_cast<UByte>(y >> 2));
    Data->add(static_cast<UByte>(y >> 10));
    return 5;
}

typedef GFxPathDataEncoder<GPodBVector<UByte, 12> > FontPathEncoder;

// FUNCTION: 0x009D91E0
template <> UInt FontPathEncoder::WriteQuad(SInt cx, SInt cy, SInt ax, SInt ay)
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
