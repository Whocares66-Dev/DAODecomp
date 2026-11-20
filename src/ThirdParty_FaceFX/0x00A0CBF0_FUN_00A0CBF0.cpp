// Candidate for 0x00A0CBF0 FUN_00A0CBF0. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace OC3Ent {
struct Face {
    static void FxFree(void* p, int bytes);
};
}

// Frees the block at [this] (count at +4 scaled by 4 bytes) and zeroes the three fields.
struct FaceFxArray {
    void* data;      // +0
    int count;       // +4
    void* unk8;      // +8
    void Clear();
};

// FUNCTION: 0x00A0CBF0
void FaceFxArray::Clear()
{
    OC3Ent::Face::FxFree(data, count * 4);
    data = 0;
    unk8 = 0;
    count = 0;
}
