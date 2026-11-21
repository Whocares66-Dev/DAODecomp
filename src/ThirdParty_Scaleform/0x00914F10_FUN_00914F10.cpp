#include <intrin.h>
struct RefObject { int unk0, unk4; struct Callbacks* unk8; };
struct Callbacks { void (__thiscall *add)(RefObject*); void (__fastcall *release)(RefObject*, int); };
struct Value { unsigned unk0, unk4; RefObject* unk8; Value* FUN_009869A0(const Value*); };
struct Table { unsigned count, mask; Value entries[1]; };

struct Buffer { Table* table; void FUN_00915360(); void FUN_00914F10(RefObject** value, unsigned hash); };
// Inserts a reference into a hash table, relocating an existing entry when needed.
// FUNCTION: 0x00914F10
void Buffer::FUN_00914F10(RefObject** value, unsigned hash) {
    FUN_00915360();
    hash &= table->mask;

    ++table->count;
    Table* t = table;
    Value* entry = &t->entries[hash];
    if (entry->unk0 == 0xfffffffe) {
        entry->unk0 = 0xffffffff;
        if (*value) (*value)->unk8->add(*value);
        entry->unk8 = *value; _ReadWriteBarrier();
        entry->unk4 = hash;
        return;
    }
    unsigned freeIndex = hash;
    do { freeIndex = (freeIndex + 1) & t->mask; } while (t->entries[freeIndex].unk0 != 0xfffffffe);
    Value* freeEntry = &t->entries[freeIndex];
    unsigned prev = entry->unk4;
    if (prev == hash) {
        if (freeEntry) freeEntry->FUN_009869A0(entry);
        if (*value) (*value)->unk8->add(*value);
        if (entry->unk8) entry->unk8->unk8->release(entry->unk8, 0);
        entry->unk8 = *value; _ReadWriteBarrier();
        entry->unk0 = freeIndex;
        entry->unk4 = hash;
    } else {
        Value* p = &t->entries[prev];
        while (p->unk0 != hash) { p = &t->entries[p->unk0]; }
        if (freeEntry) freeEntry->FUN_009869A0(entry);
        p->unk0 = freeIndex;
        if (*value) (*value)->unk8->add(*value);
        if (entry->unk8) entry->unk8->unk8->release(entry->unk8, 0);
        entry->unk8 = *value; _ReadWriteBarrier();
        entry->unk4 = hash;
        entry->unk0 = 0xffffffff;
    }
}




