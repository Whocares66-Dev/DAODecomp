struct Object { int pad0[7]; int unk1C; int pad20[4]; int unk30; int pad34[(0x2c8-0x34)/4]; int unk2c8; int unk2cc; int unk2d0; int pad2d4[(0x72c-0x2d4)/4]; };
void __fastcall FUN_009DD890(Object*);
void __fastcall FUN_009DD630(void*);
// Clears five fields, then forwards the subobject at +0x72C.\n// FUNCTION: 0x009DEF50
void __fastcall FUN_009DEF50(Object* self, void*) {
    FUN_009DD890(self);
    self->unk1C = 0;
    self->unk30 = 0;
    self->unk2c8 = 0;
    self->unk2cc = 0;
    self->unk2d0 = 0;
    FUN_009DD630((char*)self + 0x72c);
}

