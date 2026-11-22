#include "GFxImageResource.h"  // verified class header (tools/adopt.py)
// Calls slot 1 on the held object, then returns the (object, value) pair by value.
// FUNCTION: 0x00913DD0
GFxResourceKey GFxImageResource::GetPair()
{
    GFxResourceKey::KeyInterface* p = key.iface;
    if (p)
        p->AddRef(key.handle);
    return key;
}
