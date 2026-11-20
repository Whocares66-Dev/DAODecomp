struct Object;
struct Methods {
    void (__fastcall *addref)(Object*);
    void (__fastcall *release)(Object*, int);
};
struct Object { int unk0, unk4; Methods* unk8; };
struct Array { Object** unk0; unsigned unk4; void FUN_00951840(unsigned); };


// Appends a reference, acquiring the incoming object and releasing the replaced object.
// FUNCTION: 0x0096B1B0
void __fastcall FUN_0096B1B0(Array* self, int, Object** value)
{
    unsigned count = self->unk4 + 1;
    self->FUN_00951840(count);
    Object** slot = self->unk0 + count - 1;
    if (*value) (*value)->unk8->addref(*value);
    if (*slot) (*slot)->unk8->release(*slot, 0);
    *slot = *value;
}

