// Candidate for 0x00528FA0 Eclipse::IGraphicsInternal::UnregisterObject. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "Eclipse/IGraphicsInternal.h"
// FUNCTION: 0x00528FA0
void Eclipse::IGraphicsInternal::UnregisterObject(Graphics::IBaseObject* obj)
{
    objects.RemoveValue(obj);
}
