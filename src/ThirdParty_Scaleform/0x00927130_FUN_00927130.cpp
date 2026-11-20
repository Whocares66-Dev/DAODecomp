struct ArrayOwner { void* unk0; int index; };
struct Array { int unk0; int count; void FUN_00926580(int); };
// Forwards a valid stored index to the array object's element operation.
// FUNCTION: 0x00927130
void __fastcall FUN_00927130(ArrayOwner* self) {
    int index = self->index;
    if (index >= 0 && (unsigned)index < (unsigned)((Array*)self->unk0)->count)
        ((Array*)self->unk0)->FUN_00926580(index);
}
