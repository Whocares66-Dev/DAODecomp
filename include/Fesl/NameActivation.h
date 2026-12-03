#pragma once
#include "Fesl/NameRequest.h"

namespace Fesl
{

// The type-7 activation record (0x50 bytes): a copy of a NameRequest record at +4. 0x00427582 and
// 0x004348D2 build one with the constructor 0x00433760.
struct NameActivation
{
    explicit NameActivation(const NameRequest *source); // 0x00433760

    int type;           // +0x00, 7
    NameRequest record; // +0x04
};

typedef char NameActivation_size[sizeof(NameActivation) == 0x50 ? 1 : -1];

} // namespace Fesl
