namespace OC3Ent { namespace Face { void FxFree(void*, int); } }
struct Buffer { void* data; int count; int unk8; };
// Clears a FaceFX buffer and frees its counted allocation.
// FUNCTION: 0x00A0BF90
void __fastcall FUN_00A0BF90(Buffer* self) {
    OC3Ent::Face::FxFree(self->data, self->count * 0x30);
    self->data = 0;
    self->unk8 = 0;
    self->count = 0;
}
