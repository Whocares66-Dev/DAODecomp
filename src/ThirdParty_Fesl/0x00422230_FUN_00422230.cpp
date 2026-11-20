// Candidate for 0x00422230 FUN_00422230. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace DirtySDK {
int TagFieldGetNumber(void *tag, int dflt);
}

class FeslTagOwner {
public:
    void *FUN_0041fc40(const char *name);
};

class FeslChunkFlag {
public:
    FeslTagOwner *m_owner;
    int m_pad;
    bool m_flag;
    FeslChunkFlag(FeslTagOwner *owner);
};

// FUNCTION: 0x00422230
FeslChunkFlag::FeslChunkFlag(FeslTagOwner *owner)
{
    m_owner = owner;
    m_pad = 0;
    void *tag = owner->FUN_0041fc40("nextChunkFlag");
    int value = (tag != 0) ? DirtySDK::TagFieldGetNumber(tag, 0) : 0;
    m_flag = value != 0;
}
