#include "GFxMeshSet.h"  // verified class header (tools/adopt.py)
// GMemory::Alloc is absent from the verified header.
void* __stdcall FUN_00419220(unsigned);
struct GMatrix2D {
    float v[6];
    __forceinline GMatrix2D& operator=(const GMatrix2D& other) {
        v[0] = other.v[0];
        v[1] = other.v[1];
        v[2] = other.v[2];
        v[3] = other.v[3];
        v[4] = other.v[4];
        v[5] = other.v[5];
        return *this;
    }
};
struct Entry { int unk[4]; GMatrix2D value; };
struct Source { Entry* entries; unsigned count; };

struct MeshSetMatrixCopy : GFxMeshSet {
    void FUN_009D3710(Source* src);
};

// Copies the six floating-point values from each source entry into the array.
// FUNCTION: 0x009D3710
void MeshSetMatrixCopy::FUN_009D3710(Source* src) {
    if (!p64) {
        GFxArrayData* p = (GFxArrayData*)FUN_00419220(12);
        // The array header has size and capacity words at +4 and +8.
        if (p) {
            p->data = 0;
            reinterpret_cast<unsigned*>(p)[1] = 0;
            reinterpret_cast<unsigned*>(p)[2] = 0;
        } else {
            p = 0;
        }
        p64 = p;
    }
    p64->FUN_009D1930(src->count);
    for (unsigned i = 0; i < src->count; ++i) {
        static_cast<GMatrix2D*>(p64->data)[i] = src->entries[i].value;
    }
}
