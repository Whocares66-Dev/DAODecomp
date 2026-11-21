#include "../../include/GFxMeshSet.h"
#define unk1C array1.data
#define unk20 array1.a
#define unk24 array1.b
#define unk28 array2.data
#define unk2C array2.a
#define unk30 array2.b
#define unk44 ref.heap
#define unk48 ref.x
#define unk4C array4.data
#define unk50 array4.a
#define unk54 array4.b
#define unk58 p58
#define unk5C p5c
#define unk60 p60
#define unk64 p64
// FUNCTION: 0x009D4140
GFxMeshSet::GFxMeshSet(float a, float b, unsigned char c, unsigned char d) throw()
{
    unk1C = 0;
    unk20 = 0;
    unk24 = 0;
    _ReadWriteBarrier();
    unk28 = 0;
    unk2C = 0;
    unk30 = 0;
    data34.FUN_009E3730(0, 0);
    unk44 = 0;
    unk48 = 0;
    unk4C = 0;
    unk50 = 0;
    unk54 = 0;
    unk4 = a;
    unk14 = c;
    unk8 = b;
    unk15 = 0;
    unk16 = 0;
    unkC = 1.0f;
    unk17 = 0;
    unk58 = 0;
    unk10 = 1.0f;
    unk5C = 0;
    unk60 = 0;
    unk64 = 0;
    unk18 = d;
}

// Destroys the mesh set and its owned arrays.
// FUNCTION: 0x009D41C0
GFxMeshSet::~GFxMeshSet() throw()
{
    ref.clear();
    if (p58)
        GMemory::Free(p58);

    GArrayDataBase<int>* q60 = p60;
    if (q60) {
        q60->Clear();
        GMemory::Free(q60);
    }

    GFxArrayData* q64 = p64;
    if (q64) {
        q64->FUN_009D1930(0);
        if (q64->data)
            GMemory::Free(q64->data);
        GMemory::Free(q64);
    }
}
// FUNCTION: 0x009D4280
GFxMeshSet* GFxMeshSet::vfunction1(unsigned char flags)
{
    this->GFxMeshSet::~GFxMeshSet();
    if (flags & 1) {
        GMemory::Free(this);
    }
    return this;
}


