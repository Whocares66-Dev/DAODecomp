extern int DAT_00AE19D0;
typedef struct {
    void* unk00; int unk04; short unk08; short pad0a; unsigned char* unk0c; int unk10; int unk14; int unk18; int unk1c; int unk20; int unk24; int unk28; unsigned char unk2c; char pad2d[3]; int unk30; int unk34; int unk38; unsigned char unk3c;
    void* FUN_00424460(unsigned char* p, int value);
} FeslFields;
// Initializes fields and conditionally clears the output byte.
// FUNCTION: 0x00424460
void* FeslFields::FUN_00424460(unsigned char* p, int value) {
    FeslFields* self = this;

    self->unk00 = &DAT_00AE19D0;
    self->unk04 = 0;
    self->unk08 = 0;
    self->unk0c = p;
    self->unk10 = value;
    self->unk14 = 0;
    self->unk24 = 0;
    self->unk20 = 0;
    self->unk1c = 0;
    self->unk18 = 0;
    if (p) *p = 0;
    self->unk28 = 4;
    self->unk2c = 0;
    self->unk34 = 0;
    self->unk30 = 0;
    self->unk38 = 1;
    self->unk3c = 0;
    return self;
}


