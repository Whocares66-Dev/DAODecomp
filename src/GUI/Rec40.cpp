// The original translation unit of the object 0x007B19F0..0x007B1E10 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GUIPCH.h"
#include "Rec40.h"
#include <string>
#include "Rec4C.h"
#include "Rec54.h"
#include "VC8StringOperations.h"

// FUNCTION: 0x007B19F0
Rec40::Rec40(const Rec40 &src) : str00(src.str00), str1C(src.str1C)
{
    value38 = src.value38;
    value3C = src.value3C;
}

// From src/GUI/0x007B1A60_Rec4C_Rec4C_constRec4C.cpp
// FUNCTION: 0x007B1A60
Rec4C::Rec4C(const Rec4C &src) : name(src.name), other(src.other), value38(src.value38), vec(src.vec)
{
}

// FUNCTION: 0x007B1AE0
Rec54::Rec54(const Rec54 &src) : str00(src.str00), str1C(src.str1C), str38(src.str38)
{
}
