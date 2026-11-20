struct Block { int words[8]; };
struct Ref { int unk0[2]; void (__thiscall **unk8)(Ref*); };
typedef struct {
    Block unk0;
    float unk20, unk24, unk28, unk2c, unk30, unk34;
    int unk38;
    float unk3c;
    int unk40, unk44;
    short unk48;
    char unk4a, unk4b;
    Ref* unk4c;
    void* FUN_00966170(const void* source);
} Data;
__forceinline void retain(Ref* p) { if (p) p->unk8[0](p); }
// Copies the fields and retains the referenced object.
// FUNCTION: 0x00966170
void* Data::FUN_00966170(const void* source) {
    const Data* src = (const Data*)source;
    Data* self = this;
    self->unk0 = src->unk0;
    self->unk20 = src->unk20; self->unk24 = src->unk24;
    self->unk28 = src->unk28; self->unk2c = src->unk2c;
    self->unk30 = src->unk30; self->unk34 = src->unk34;
    self->unk38 = src->unk38; self->unk3c = src->unk3c;
    self->unk40 = src->unk40; self->unk44 = src->unk44;
    self->unk48 = src->unk48; self->unk4a = src->unk4a; self->unk4b = src->unk4b;
    retain(src->unk4c);
    self->unk4c = src->unk4c;
    return self;
}



