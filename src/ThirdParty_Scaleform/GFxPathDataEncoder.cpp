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
