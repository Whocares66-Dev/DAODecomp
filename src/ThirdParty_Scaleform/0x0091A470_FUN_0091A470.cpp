#include <windows.h>
struct Ref { unsigned length; int unk4; LONG refs; unsigned char text[1]; };
struct RCPtr { Ref* p; void Assign(const RCPtr&); };
struct EntryValue { RCPtr key; int unk4; };
struct Object { int next; EntryValue value; void* FUN_00918890(const int*); };
struct Table { unsigned count, mask; Object entries[1]; };
struct RefArg { EntryValue* value; };
struct HashArg { volatile unsigned value; };
unsigned __stdcall FUN_0090F100(const unsigned char*, unsigned, unsigned);
void __fastcall FUN_00919500(Table**, void*, unsigned);
// Inserts an entry into the hash table, relocating a collision if needed.
// FUNCTION: 0x0091A470
void __fastcall FUN_0091A470(Table** table, RefArg arg, HashArg hash)
{
    if (!*table) ((void (__thiscall *)(Table**, unsigned))FUN_00919500)(table, 8);
    else if ((*table)->count * 5 > (*table)->mask * 4 + 4)
        ((void (__thiscall *)(Table**, unsigned))FUN_00919500)(table, (*table)->mask * 2 + 2);
    Table* data = *(Table* volatile*)table;
    unsigned index = hash.value;
    index &= data->mask;
    ++data->count;
    Object* entry = &(*table)->entries[index];
    if (entry->next == -2) {
        entry->next = -1;
        entry->value.key.p = arg.value->key.p;
        InterlockedExchangeAdd(&entry->value.key.p->refs, 1);
        entry->value.unk4 = arg.value->unk4;
        return;
    }
    unsigned freeIndex = index;
    unsigned mask = (*table)->mask;
    do { freeIndex = (freeIndex + 1) & mask; } while ((*table)->entries[freeIndex].next != -2);
    Object* freeEntry = &(*table)->entries[freeIndex];
    EntryValue* value = &entry->value;
    unsigned len = value->key.p->length & 0x7fffffff; const unsigned char* text = value->key.p->text; unsigned h = FUN_0090F100(text, len, 0x1505);
    if ((h & mask) == index) {
        if (freeEntry) freeEntry->FUN_00918890((int*)entry);
        value->key.Assign(arg.value->key);
        value->unk4 = arg.value->unk4;
        entry->next = freeIndex;
        return;
    }
    {
        mask = (*table)->mask;
        len = value->key.p->length & 0x7fffffff; text = value->key.p->text; h = FUN_0090F100(text, len, 0x1505);
        Object* prev = &(*table)->entries[h & mask];
        while (prev->next != index) prev = &(*table)->entries[prev->next];
        if (freeEntry) freeEntry->FUN_00918890((int*)entry);
        prev->next = freeIndex;
        value->key.Assign(arg.value->key);
        value->unk4 = arg.value->unk4;
        entry->next = -1;
        return;
    }
}

