// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "../../include/GFxResourceLib/ResourceSlot.h"

// FUNCTION: 0x0090BE50
GFxResourceLib::ResolveState GFxResourceWeakLib::BindResourceKey(GFxResourceLib::BindHandle *phandle,
                                                                 const GFxResourceKey &k)
{
    GLock::Locker lock(&ResourceLock);

    ResourceNode* pnode = Resources.get(k);
    if (pnode)
    {
        if (pnode->IsResource())
        {
            if (pnode->pResource->AddRef_NotZero())
            {
                phandle->pResource = pnode->pResource;
                phandle->State = GFxResourceLib::RS_Available;
                return GFxResourceLib::RS_Available;
            }
            Resources.remove(k);
        }
        else
        {
            phandle->pSlot = pnode->pResolver;
            phandle->State = GFxResourceLib::RS_WaitingResolve;
            phandle->pSlot->AddRef();
            return phandle->State;
        }
    }

    ResourceSlot* pslot = new ResourceSlot(this, k);
    if (!pslot)
        return GFxResourceLib::RS_Error;

    ResourceNode node;
    node.Type = ResourceNode::Node_Resolver;
    node.pResolver = pslot;
    Resources.add(node);

    phandle->pSlot = pslot;
    phandle->State = GFxResourceLib::RS_NeedsResolve;
    return GFxResourceLib::RS_NeedsResolve;
}
