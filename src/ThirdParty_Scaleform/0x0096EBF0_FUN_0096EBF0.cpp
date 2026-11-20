namespace GMemory { void* __stdcall Alloc(unsigned); void __stdcall Free(void*); }
struct Data { int a,b,c,d; };
struct Result { char pad[0x9ca]; char unk9CA; };
struct Object;
struct VTable { void* pad[15]; void (__thiscall *v3c)(Object*); Result* (__thiscall *v40)(Object*); };
struct Object { VTable* vt; char pad4[0x66]; unsigned char unk6A; char pad6B[0x31]; Data* unk9C; };
// Copies or clears a four-word value and updates the associated state.
// FUNCTION: 0x0096EBF0
void __fastcall FUN_0096EBF0(Object* self, void*, Data* value) {
    Data* old = self->unk9C;
    bool changed = (value != 0) != (old != 0);
    if (!value) {
        GMemory::Free(old);
        self->unk6A &= ~1;
        self->unk9C = value;
    } else {
        if (!old) self->unk9C = (Data*)GMemory::Alloc(16);
        *self->unk9C = *value;
        self->unk6A |= 1;
    }
    self->vt->v40(self)->unk9CA = 1;
    if (changed) self->vt->v3c(self);
}
