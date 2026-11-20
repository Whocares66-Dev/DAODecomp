struct RefObject {
    int unk0, unk4;
    void (__thiscall **unk8)(RefObject*);
};
struct Pair { int a, b; };
struct Value {
    Pair pair;
    RefObject* unk8;
    int unkC, unk10;
};
// Copies the fields and retains the referenced object.
// FUNCTION: 0x00922D00
Value* __fastcall FUN_00922D00(Value* self, void*, const Value* other)
{
    int a = other->pair.a;
    int b = other->pair.b;
    self->pair.a = a;
    self->pair.b = b;
    RefObject* ref = other->unk8;
    if (ref)
        ref->unk8[0](ref);
    self->unk8 = other->unk8;
    self->unkC = other->unkC;
    self->unk10 = other->unk10;
    return self;
}
