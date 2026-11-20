struct Sub { void FUN_00994250(int); void FUN_00994200(int); };
struct Obj { int pad[4]; Sub* sub; int unk14[16]; int unk54; int unk58; };
// FUNCTION: 0x00998960
void __fastcall FUN_00998960(Obj* self) {
    self->sub->FUN_00994250(self->unk58);
    self->sub->FUN_00994200(self->unk54);
}
