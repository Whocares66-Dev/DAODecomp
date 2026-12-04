// The original translation unit of the object 0x0069F780..0x0069F7E0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "StringHandlePair.h"

// From src/Core/0x0069F780_StringHandlePair_StringHandlePair.cpp
// FUNCTION: 0x0069F780
StringHandlePair::~StringHandlePair()
{
    res.Release();
}
