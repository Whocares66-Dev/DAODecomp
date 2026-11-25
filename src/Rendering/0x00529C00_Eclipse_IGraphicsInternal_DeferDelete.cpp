// Candidate for 0x00529C00 Eclipse::IGraphicsInternal::DeferDelete. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "Eclipse/IGraphicsInternal.h"
// FUNCTION: 0x00529C00
void Eclipse::IGraphicsInternal::DeferDelete(unsigned int obj)
{
    deferredDeletes.push_back(obj);
}
