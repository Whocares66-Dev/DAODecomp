struct Obj { int unk0, unk4, unk8, unkC; Obj(int value); };
__declspec(noinline) Obj::Obj(int value) { unk4 = value; unk0 = 0; unkC = 0; unk8 = 0; }
struct FUN_009568F0 : Obj {
    int unk10;
    FUN_009568F0(int value, int field);
};
// FUNCTION: 0x009568F0
FUN_009568F0::FUN_009568F0(int value, int field) : Obj(value) { unk10 = field; }
