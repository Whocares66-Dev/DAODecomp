// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR-
#pragma inline_depth(0)
#include "Fesl/FeslUnknown_004424B0.h"
#pragma inline_depth()
#include <new>

#pragma inline_depth(0)
// FUNCTION: 0x00442230 Fesl::UserKey::`scalar deleting destructor'
// FUNCTION: 0x004424B0 Fesl::UserKey::UserKey
// FUNCTION: 0x004424E0 Fesl::UserKey::~UserKey
void EmitUserKey(void *p, __int64 a, __int64 b)
{
    Fesl::UserKey *k = new (p) Fesl::UserKey(a, b);
    k->~UserKey();
}
#pragma inline_depth()
