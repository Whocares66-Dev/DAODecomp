// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "GFxResourceLib/ResourceSlot.h"

// FUNCTION: 0x0090B0F0 GFxResourceKey::~GFxResourceKey

// FUNCTION: 0x0090B110 GFxResourceWeakLib::ResourceNode::operator==

// FUNCTION: 0x0090B240
const char *GFxResourceLib::ResourceSlot::GetError() const
{
    return ErrorMessage.ToCStr();
}

// FUNCTION: 0x0090B310 GFxString::~GFxString

// FUNCTION: 0x0090B330
GFxResourceLib::ResourceSlot::ResourceSlot(GFxResourceWeakLib *plib, const GFxResourceKey &key)
{
    SetRefCountMode(GFC_REFCOUNT_THREADSAFE);
    pLib = plib;
    State = Resolve_InProgress;
    pResource = 0;
    Key = key;
}

// FUNCTION: 0x0090B410 std::ghash_set<GFxResourceWeakLib::ResourceNode,GFxResourceWeakLib::ResourceNode::HashOp,GFxResourceWeakLib::ResourceNode::HashOp,std::ghashset_cached_entry<GFxResourceWeakLib::ResourceNode,GFxResourceWeakLib::ResourceNode::HashOp> >::remove_alt<GFxResourceKey>

// FUNCTION: 0x0090BBA0
GFxResourceLib::ResourceSlot::~ResourceSlot()
{
    GLock::Locker lock(&pLib->ResourceLock);
    if (State == Resolve_InProgress)
        pLib->Resources.remove(Key);
    else if (pResource)
        pResource->Release();
}
