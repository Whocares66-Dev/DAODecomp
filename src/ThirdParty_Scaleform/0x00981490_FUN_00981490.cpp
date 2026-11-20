struct Entry;
struct EntryOps { void* unk0; void (__fastcall *release)(Entry*, int); };
struct Entry { int unk0, unk4; EntryOps* unk8; };
struct Array { Entry** data; unsigned size; void FUN_00951840(unsigned); };
// Appends a null entry, releasing the existing entry in that slot.
// FUNCTION: 0x00981490
void __fastcall FUN_00981490(char* p)
{
    Array* a = (Array*)(p + 0xd8);
    unsigned n = a->size + 1;
    a->FUN_00951840(n);
    Entry** slot = &a->data[n - 1];
    if (*slot) (*slot)->unk8->release(*slot, 0);
    *slot = 0;
}
