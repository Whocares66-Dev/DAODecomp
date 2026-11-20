struct ScaleformObject {
    char pad0[0x14];
    ScaleformObject* child;
    char pad18[0x14];
    struct { char pad0[0xc]; int unk38; unsigned short count; __forceinline void decrement() { count += 0xffff; } } unk2C;
    float value;
    int unk44;
    char pad48[0x1c];
    union { unsigned short flags; struct { unsigned char flagByte; unsigned char unk65; }; };
    __declspec(noinline) void FUN_00998740(bool first, bool second);
    void FUN_009995F0(int a, int b, int c);
    void FUN_00999770(int param);
};
void ScaleformObject::FUN_00998740(bool first, bool second)
{
    if ((flagByte & 1) == 0 && first) flags |= 8;
    else flags &= 0xfff7;
    value = 0.0f;
    if (second) flags |= 0x10;
}
// Updates nested state and forwards its data.
// FUNCTION: 0x00999770
void ScaleformObject::FUN_00999770(int param)
{
    unk44 = param;
    child->unk2C.decrement();
    child->FUN_00998740(true, false);
    child->FUN_009995F0(unk2C.unk38 + unk44, 0, child->unk65 & 0xffffff01);
}



