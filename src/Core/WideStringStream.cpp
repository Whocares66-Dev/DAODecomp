// The original translation unit of the object 0x004D2660..0x004D2A60 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/CorePCH.h"
#include "WideStringStream.h"

// The original CpuFeatures translation unit, restored from the exe's layout:
// its object runs from 0x004D2480 to 0x004D2640, after the Messages object
// (Messages::FromText 0x004D2320) and before the WideStringStream object
// (0x004D2640), with the functions in this order (the two __except
// filter/handler funclets of each detector, 0x004D24DC/0x004D24EC and
// 0x004D258D/0x004D259D, come with their functions). tools/tu_extent.py
// 0x004D2600.
#include <excpt.h>
#include "CpuFeatures.h"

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
