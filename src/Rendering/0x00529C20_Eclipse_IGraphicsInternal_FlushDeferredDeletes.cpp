// Candidate for 0x00529C20 Eclipse::IGraphicsInternal::FlushDeferredDeletes. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class PtrVector {
public:
    void DeleteAll(unsigned char release);
    int unk0;
};

namespace Eclipse {
class IGraphicsInternal {
public:
    char pad0[0x174];
    PtrVector unk174;
    void FlushDeferredDeletes();
};
}

// FUNCTION: 0x00529C20
void Eclipse::IGraphicsInternal::FlushDeferredDeletes()
{
    unk174.DeleteAll(0);
}
