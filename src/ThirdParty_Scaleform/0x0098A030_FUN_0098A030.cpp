struct Target_009898A0;
struct Ref_0098A030 {
    char pad0[8];
    struct Vtable { void* unk0; void (__fastcall *unk4)(Ref_0098A030*, int); } *unk8;
};
struct Entry_0098A030 { int pad0[3]; int unkC; };
struct Container_0098A030 { int unk0; unsigned unk4; };
struct Target_009898A0 {
    int pad0[3];
    Ref_0098A030* unkC;
    int pad10[3];
    Container_0098A030* unk1C;
    unsigned unk20;
    Entry_0098A030* FUN_00987770();
};
class Owner_009898A0 {
public:
    Target_009898A0* FUN_009898A0(Target_009898A0*, int);
    int FUN_0098A030(int);
};
// Returns the current entry's value and releases the temporary iterator.
// FUNCTION: 0x0098A030
int Owner_009898A0::FUN_0098A030(int arg)
{
    Target_009898A0 tmp;
    FUN_009898A0(&tmp, arg);
    int result = 0;
    if (tmp.unk20 < tmp.unk1C->unk4) {
        int value = tmp.FUN_00987770()->unkC;
        if (value) result = value;
    }
    if (tmp.unkC) tmp.unkC->unk8->unk4(tmp.unkC, 0);
    return result;
}
