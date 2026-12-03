// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include <stdio.h>
#include "Fesl/TxnPacket.h"
#include "Fesl/FeslUnknown_004221B0.h"
#include "Fesl/NextChunkReader.h"
#include "Fesl/FeslUnknown_004422B0.h"
#include "DirtySDK/TagField.h"

static __forceinline bool ReadHistoryText(Fesl::TxnPacket *owner, const char *key, char *dest)
{
    unsigned char *field = owner->Find(key);
    if (field)
    {
        DirtySDK::TagFieldGetString(field, reinterpret_cast<unsigned char *>(dest), 32, (unsigned char *)"");
        return true;
    }
    dest[0] = 0;
    return false;
}

// Initializes the empty tree: zeroed anchor pointing at itself, no nodes.
// From src/ThirdParty_Fesl/0x004422F0_FUN_004422F0.cpp
// FUNCTION: 0x004422F0
Fesl::FeslUnknown_004422B0::FeslUnknown_004422B0(const FeslUnknown_0041CE70 &allocator)
    : sentinel(), count(0), allocator(allocator)
{
    sentinel.mpNodeRight = &sentinel;
    sentinel.mpNodeLeft = &sentinel;
    sentinel.mpNodeParent = 0;
    sentinel.mColor = 0;
    count = 0;
}
