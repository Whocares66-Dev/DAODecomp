#include <windows.h>
struct RCNode { int unk0, unk4; volatile LONG refCount; };
struct RCPtr { RCNode* p; void Assign(const RCPtr&); };
struct Entry { unsigned next, hash; RCPtr value; };
struct Table { unsigned count, mask; Entry entries[1]; };
struct Object {
    Table* table;
    void FUN_00919680(unsigned);
    void FUN_0091AE40(const RCPtr*, unsigned);
};
// Inserts an entry into the hash table, relocating an occupied hash when needed.
// FUNCTION: 0x0091AE40
void Object::FUN_0091AE40(const RCPtr* value, unsigned hash)
{
    if (!table) FUN_00919680(8);
    else if (table->count * 5 > table->mask * 4 + 4) FUN_00919680(table->mask * 2 + 2);
    hash &= table->mask;
    ++table->count;
    Table* t = table;
    Entry* e = &t->entries[hash];
    if (e->next == (unsigned)-2) {
        e->next = -1;
        e->value.p = value->p;
        InterlockedExchangeAdd(&e->value.p->refCount, 1);
        e->hash = hash;
        return;
    }
    unsigned freeIndex = hash;
    do { freeIndex = (freeIndex + 1) & t->mask; } while (t->entries[freeIndex].next != (unsigned)-2);
    unsigned oldHash = e->hash;
    Entry* dest = &t->entries[freeIndex];
    if (oldHash == hash) {
        if (dest) { dest->next = e->next; dest->hash = e->hash; dest->value.p = e->value.p; InterlockedExchangeAdd(&dest->value.p->refCount, 1); }
        e->value.Assign(*value);
        e->next = freeIndex;
        e->hash = hash;
    } else {
        Entry* prev = &t->entries[oldHash];
        while (prev->next != hash) prev = &t->entries[prev->next];
        if (dest) { dest->next = e->next; dest->hash = e->hash; dest->value.p = e->value.p; InterlockedExchangeAdd(&dest->value.p->refCount, 1); }
        prev->next = freeIndex;
        e->value.Assign(*value);
        e->hash = hash;
        e->next = -1;
    }
}


