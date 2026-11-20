struct RCPtr { int unk0; void Assign(const RCPtr&); };
struct RefObject;
struct RefOps { void (__fastcall *add)(RefObject*); void (__fastcall *release)(RefObject*, int); };
struct RefObject { int unk0, unk4; RefOps* unk8; };
void __fastcall FUN_00924950(int*);
struct Value {
    char pad0[0x10];
    RCPtr unk10, unk14;
    RefObject* unk18;
    int* unk1C;
    int unk20;
    unsigned short unk24, unk26;
    unsigned char unk28, unk29;
    unsigned short unk2A;
    Value& FUN_00925AC0(const Value& other);
};
// Copies the reference-counted fields and scalar values from another object.
// FUNCTION: 0x00925AC0
Value& Value::FUN_00925AC0(const Value& other) {
    unk10.Assign(other.unk10);
    unk14.Assign(other.unk14);
    RefObject* p = other.unk18; if (p) p->unk8->add(p);
    if (unk18) unk18->unk8->release(unk18, 0);
    unk18 = other.unk18;
    int* q = other.unk1C; if (q) ++*q;
    if (unk1C) FUN_00924950(unk1C);
    unk1C = other.unk1C;
    unk20 = other.unk20;
    unk24 = other.unk24;
    unk26 = other.unk26;
    unk28 = other.unk28;
    unk2A = other.unk2A;
    return *this;
}

