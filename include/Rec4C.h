#pragma once

// The legacy includer pushed Math for the inline vector declaration.
#if defined(Math) && defined(v)
#pragma pop_macro("Math")
#endif

#include "ECBase/ECString.h"
#include "Math/VectorUA4f.h"

class Rec4C
{
  public:
    Rec4C(const Rec4C &src);
    ECBase::ECString name;  // +0x0
    ECBase::ECString other; // +0x1C
    int value38;            // +0x38
    Math::VectorUA4f vec;   // +0x3C
};
