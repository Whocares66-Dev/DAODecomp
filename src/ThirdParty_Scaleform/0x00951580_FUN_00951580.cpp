#include <string.h>

typedef struct { void (__fastcall *add)(void*); void (__fastcall *release)(void*, int); } RefVtable;
typedef struct { int unk0, unk4; RefVtable* unk8; } RefLayout;
typedef struct {
    int unk0[8];
    float unk20, unk24, unk28, unk2C, unk30, unk34;
    int unk38; float unk3C; int unk40, unk44; short unk48; char unk4A, unk4B;
    RefLayout* unk4C;
} Data;
// Copies fields and updates the referenced object.
// FUNCTION: 0x00951580
Data* __fastcall FUN_00951580(Data* self, void*, const Data* src) {
    memcpy(self->unk0, src->unk0, 32);
    self->unk20=src->unk20; self->unk24=src->unk24; self->unk28=src->unk28;
    self->unk2C=src->unk2C; self->unk30=src->unk30; self->unk34=src->unk34;
    self->unk38=src->unk38; self->unk3C=src->unk3C; self->unk40=src->unk40; self->unk44=src->unk44;
    self->unk48=src->unk48; self->unk4A=src->unk4A; self->unk4B=src->unk4B;
    RefLayout* ref = src->unk4C;
    if (ref) ref->unk8->add(ref);
    if (self->unk4C) self->unk4C->unk8->release(self->unk4C, 0);
    self->unk4C=src->unk4C;
    return self;
}



