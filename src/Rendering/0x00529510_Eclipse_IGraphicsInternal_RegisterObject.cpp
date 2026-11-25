// Candidate for 0x00529510 Eclipse::IGraphicsInternal::RegisterObject. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "Eclipse/IGraphicsInternal.h"
// FUNCTION: 0x00529510
void Eclipse::IGraphicsInternal::RegisterObject(Graphics::IBaseObject* obj)
{
    objects.push_back(obj);
}
