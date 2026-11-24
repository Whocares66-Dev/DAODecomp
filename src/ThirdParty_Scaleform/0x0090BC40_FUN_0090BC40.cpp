// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "../../include/GFxResourceLib/ResourceSlot.h"

// FUNCTION: 0x0090BC40
void GFxResourceLib::ResourceSlot::Resolve(GFxResource* pres)
{
    GLock::Locker lock(&pLib->ResourceLock);

    pres->AddRef();
    pResource = pres;
    State = Resolve_Success;

    GFxResourceWeakLib::ResourceNode* pnode = pLib->Resources.get(Key);
    pnode->pResource = pres;
    pnode->Type = GFxResourceWeakLib::ResourceNode::Node_Resource;
    pres->SetOwnerResourceLib(pLib);

    ResolveComplete.SetEvent();
}
