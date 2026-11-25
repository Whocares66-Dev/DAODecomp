// Candidate for 0x00529C20 Eclipse::IGraphicsInternal::FlushDeferredDeletes. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class PtrVector {
public:
    void DeleteAll(unsigned char release);
    int unk0;
};

#include "Eclipse/IGraphicsInternal.h"
// FUNCTION: 0x00529C20
void Eclipse::IGraphicsInternal::FlushDeferredDeletes()
{
    deferredDeletes.DeleteAll(0);
}
