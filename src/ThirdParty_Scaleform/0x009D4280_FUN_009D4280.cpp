// Destructs the mesh set; frees its memory when bit 0 of the flag is set.
class GMemory {
public:
    static void __stdcall Free(void* ptr);
};

class GFxMeshSet {
public:
    ~GFxMeshSet();
    GFxMeshSet* vfunction1(unsigned char flags);
};

// FUNCTION: 0x009D4280
GFxMeshSet* GFxMeshSet::vfunction1(unsigned char flags)
{
    this->GFxMeshSet::~GFxMeshSet();
    if (flags & 1) {
        GMemory::Free(this);
    }
    return this;
}
