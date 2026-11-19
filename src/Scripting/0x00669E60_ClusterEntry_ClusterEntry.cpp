// Candidate for 0x00669E60 ClusterEntry::~ClusterEntry. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Core {
class PointerArray {
public:
    int unk0;
    int unk4;
    void Free();
};
}

class ClusterEntry {
public:
    int unk0;
    int unk4;
    Core::PointerArray arr8;
    Core::PointerArray arr10;
    Core::PointerArray arr18;
    ~ClusterEntry();
};

// FUNCTION: 0x00669E60
ClusterEntry::~ClusterEntry()
{
    arr18.Free();
    arr10.Free();
    arr8.Free();
}
