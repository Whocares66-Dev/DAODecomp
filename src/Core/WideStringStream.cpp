// The original translation unit of the object 0x004D2640..0x004D2A60 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/CorePCH.h"
#include "WideStringStream.h"

// FUNCTION: 0x004D2640
WideStringStream::~WideStringStream()
{
}

// FUNCTION: 0x004D2660
ECBase::ECString WideStringStream::str() const
{
    ECBase::ECString text;
    text.Assign(stream.str().c_str());
    return text;
}

// FUNCTION: 0x004D29C0
wint_t WideStringStream::Peek()
{
    return stream.peek();
}

// FUNCTION: 0x004D29D0
bool WideStringStream::AtEnd()
{
    bool atEnd;
    if (stream.eof())
        atEnd = true;
    else
        atEnd = (wint_t)Peek() == WEOF;
    return atEnd;
}

// Reads a number from the wide stream and keeps its low byte.
// FUNCTION: 0x004D29F0
std::wistream &__cdecl FUN_004D29F0(std::wistream &stream, unsigned char &value)
{
    unsigned int number = 0;
    stream >> number;
    value = (unsigned char)number;
    return stream;
}

// FUNCTION: 0x004D2A20
WideStringStream::WideStringStream()
{
}

// FUNCTION: 0x004D2A30
WideStringStream *WideStringStream::GetLine(ECBase::ECString &line)
{
    std::getline(stream, line, stream.widen(L'\n'));
    return this;
}
