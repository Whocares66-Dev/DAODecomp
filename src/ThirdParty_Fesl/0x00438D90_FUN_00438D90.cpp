namespace Physics {
class MemoryReadStream {
public:
    void vfunction8(const void* p);
};
}
struct FUN_00438D90_Sub {
    int unk0, unk4, unk8;
    Physics::MemoryReadStream s;
    void FUN_00433270(void* p, unsigned n);
};
struct FUN_00438D90_Obj {
    FUN_00438D90_Sub a;
    FUN_00438D90_Sub b;
    FUN_00438D90_Obj* FUN_00438D90(int* param, int* param2);
};
// FUNCTION: 0x00438D90
FUN_00438D90_Obj* FUN_00438D90_Obj::FUN_00438D90(int* param, int* param2)
{
    a.unk0 = 0;
    a.unk4 = 0;
    a.unk8 = 0;
    a.s.vfunction8((char*)param + 0xc);
    a.FUN_00433270((void*)param[0], param[1]);
    FUN_00438D90_Sub* pb = &b;
    pb->unk0 = 0;
    pb->unk4 = 0;
    pb->unk8 = 0;
    pb->s.vfunction8((char*)param2 + 0xc);
    pb->FUN_00433270((void*)param2[0], param2[1]);
    return this;
}
