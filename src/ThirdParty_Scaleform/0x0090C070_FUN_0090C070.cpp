// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxResource.h"
// GFxResourceWeakLib::UnpinAll: releases every pinned resource of the strong library and empties its pin set.
// The exe calls this instantiation's clear out of line (0x0090B3D0) here.
template<> void GTL::ghash_set<GFxResource*, GFxResourceLib::GFxResourcePtrHashFunc, GFxResourceLib::GFxResourcePtrHashFunc, GTL::ghashset_entry<GFxResource*, GFxResourceLib::GFxResourcePtrHashFunc> >::clear();
// FUNCTION: 0x0090C070
void GFxResourceWeakLib::UnpinAll()
{
    GLock::Locker lock(&ResourceLock);
    if (pStrongLib)
    {
        GFxResourceLib::PinHashSet::iterator ihash = pStrongLib->PinSet.begin();
        for (; ihash != pStrongLib->PinSet.end(); ++ihash)
            (*ihash)->Release();
        pStrongLib->PinSet.clear();
    }
}
