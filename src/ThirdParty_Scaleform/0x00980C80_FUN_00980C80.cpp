struct Object;
struct Methods {
    void (__thiscall *addRef)(Object*);
    void (__fastcall *release)(Object*, int);
};
struct Object { int unk0; int unk4; Methods* unk8; };
struct FUN_00980C80_owner {
    int unk0;
    Object* unk4;
    unsigned char unk8;
    void FUN_00980C80(Object* value, bool flag);
};
// Replaces the retained object and updates its ownership flag.
// FUNCTION: 0x00980C80
void FUN_00980C80_owner::FUN_00980C80(Object* value, bool flag) {
    if (unk4 && !(unk8 & 1))
        unk4->unk8->release(unk4, 0);
    unk4 = value;
    if (flag) unk8 |= 1; else unk8 &= ~1;
    if (value && !(unk8 & 1))
        value->unk8->addRef(value);
}
