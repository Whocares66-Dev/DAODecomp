struct RefOps { void (__thiscall *addRef)(void*); };
struct RefObject { int unk0, unk4; RefOps* unk8; };
struct Pair { int a, b; };
struct FUN_00986030_Data {
    Pair unk0;
    RefObject* unk8;
    FUN_00986030_Data(const FUN_00986030_Data& other);
};
// Copies two values and retains the referenced object.
// FUNCTION: 0x00986030
FUN_00986030_Data::FUN_00986030_Data(const FUN_00986030_Data& other) {
    int a = other.unk0.a; int b = other.unk0.b; unk0.a = a; unk0.b = b;
    RefObject* p = other.unk8;
    if (p) p->unk8->addRef(p);
    unk8 = other.unk8;
}
