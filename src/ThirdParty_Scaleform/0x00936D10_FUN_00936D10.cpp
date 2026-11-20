namespace GMemory { void __stdcall Free(void* ptr); }
struct Owner936D10 {
    void FUN_00934BF0(int value);
    void* data;
};
// Forwards cleanup, then frees the stored allocation.
// FUNCTION: 0x00936D10
void __fastcall FUN_00936D10(Owner936D10* self) {
    self->FUN_00934BF0(0);
    if (self->data)
        GMemory::Free(self->data);
}
