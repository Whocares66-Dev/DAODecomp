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
    std::wstring name;    // +0x0 own, 2 files; also: ? data (used, 1 files), ? name
                          // (used, 1 files)
    std::wstring other;   // +0x1C own, 2 files; also: ? other (used, 1 files)
    int unk38;            // +0x38 own, 2 files; also: ? unk38 (used, 1 files)
    Math::VectorUA4f vec; // +0x3C own, 2 files [width from tsv]; also: ? vec (used, 1 files)
};
