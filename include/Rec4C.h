#pragma once

// The legacy includer pushed Math for the inline vector declaration.
#if defined(Math) && defined(v)
#pragma pop_macro("Math")
#endif

#include "Math/VectorUA4f.h"
#include "VC8StringOperations.h"

class Rec4C
{
  public:
    Rec4C(const Rec4C &src);
    std::wstring name;    // +0x0
    std::wstring other;   // +0x1C
    int value38;          // +0x38
    Math::VectorUA4f vec; // +0x3C
};
