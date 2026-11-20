// Candidate for 0x00438690 FUN_00438690. Check: python tools/daocheck.py <this file>

namespace Physics {
class MemoryReadStream {
public:
    // 0x0041CE70 Physics::MemoryReadStream::vfunction8: one stack argument (a pointer)
    void vfunction8(const void* p);
};
}

// Stand-in for a 0x10-byte sub-object: three ints and a stream at +0xc.
struct FUN_00438690_Sub {
    int unk0, unk4, unk8;
    Physics::MemoryReadStream s;
    // 0x00433270 FUN_00433270: two stack arguments (pointer, size), returns nothing
    void FUN_00433270(void* p, unsigned n);
};

// Stand-in for the object this function fills (size 0x20).
struct FUN_00438690_Obj {
    FUN_00438690_Sub a;
    FUN_00438690_Sub b;
    // FUN_00438690 itself
    FUN_00438690_Obj* FUN_00438690(int* param);
};

// FUNCTION: 0x00438690
FUN_00438690_Obj* FUN_00438690_Obj::FUN_00438690(int* param)
{
    a.unk0 = 0;
    a.unk4 = 0;
    a.unk8 = 0;
    a.s.vfunction8((char*)param + 0xc);
    a.FUN_00433270((void*)param[0], param[1]);
    FUN_00438690_Sub* pb = &b;
    pb->unk0 = 0;
    pb->unk4 = 0;
    pb->unk8 = 0;
    pb->s.vfunction8((char*)param + 0x1c);
    pb->FUN_00433270((void*)param[4], param[5]);
    return this;
}
