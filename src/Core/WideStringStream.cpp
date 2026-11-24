#include "WideStringStream.h"

// FUNCTION: 0x004D2640
WideStringStream::~WideStringStream()
{
}

// FUNCTION: 0x004D2A20
WideStringStream::WideStringStream()
{
}

// FUNCTION: 0x004D2660
ECBase::ECString WideStringStream::str() const
{
    ECBase::ECString text;
    text.Assign(stream.str().c_str());
    return text;
}
