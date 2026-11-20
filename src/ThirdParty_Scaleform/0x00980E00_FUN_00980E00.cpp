struct GASValue {
    struct { int unk0[2]; struct { void (__thiscall *unk0)(void*); }* unk8; }* unk0;
    void* unk4;
    unsigned char unk8;
    void FUN_00980C80(void*, int);
    void FUN_00980E00(const GASValue*, unsigned char);
};
// Copies the value and conditionally retains its associated objects.
// FUNCTION: 0x00980E00
void GASValue::FUN_00980E00(const GASValue* src, unsigned char flags) {
    unk8 = flags;
    unk0 = src->unk0;
    if (!(flags & 2) && unk0) unk0->unk8->unk0(unk0);
    unk4 = 0;
    if (src->unk4) FUN_00980C80(src->unk4, src->unk8 & 0xffffff01);
}
