typedef struct { void (__fastcall *unk0)(void*); void (__fastcall *unk4)(void*, int); } Vtable;
typedef struct { int unk0, unk4; Vtable* unk8; } Object;
typedef struct { Object* unk0; char unk4; int unk8; } Entry;
typedef struct {
    Entry* unk0; int unk4;
    void FUN_00934BF0(int);
    void FUN_009361D0(Entry*);
} Array;
// Appends an entry and updates its reference count.
// FUNCTION: 0x009361D0
void Array::FUN_009361D0(Entry* entry) {
    int count = unk4 + 1;
    FUN_00934BF0(count);
    Entry* dest = &unk0[count - 1];
    if (entry->unk0) entry->unk0->unk8->unk0(entry->unk0);
    if (dest->unk0) dest->unk0->unk8->unk4(dest->unk0, 0);
    dest->unk0 = entry->unk0;
    dest->unk4 = entry->unk4;
    dest->unk8 = entry->unk8;
}
