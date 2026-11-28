#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
struct Entry
{
    unsigned next, hash, value;
};
struct Table
{
    unsigned count, mask;
    Entry entries[1];
};
struct HashTable
{
    Table *table;
    void FUN_0099EB90(unsigned);
    void FUN_0099F3F0(unsigned *, unsigned);
};
// Inserts a value into the hash table, relocating a colliding entry when
// needed.
// FUNCTION: 0x0099F3F0
void HashTable::FUN_0099F3F0(unsigned *value, unsigned hash)
{
    if (!table)
        FUN_0099EB90(8);
    else if (table->count * 5 > table->mask * 4 + 4)
        FUN_0099EB90(table->mask * 2 + 2);
    Table *header = table;
    unsigned index = (volatile unsigned &)hash;
    _ReadWriteBarrier();
    index &= header->mask;
    _ReadWriteBarrier();
    header->count++;
    Table *t = table;
    Entry *e = &t->entries[index];
    unsigned next = e->next;
    if (next == -2)
    {
        unsigned v = *value;
        e->next = -1;
        _ReadWriteBarrier();
        e->value = v;
        e->hash = index;
        return;
    }
    unsigned freeIndex = index;
    do
    {
        freeIndex = (freeIndex + 1) & t->mask;
    } while (t->entries[freeIndex].next != -2);
    Entry *freeEntry = &t->entries[freeIndex];
    if (e->hash == index)
    {
        if (freeEntry)
        {
            freeEntry->next = next;
            freeEntry->hash = e->hash;
            freeEntry->value = e->value;
        }
        e->value = *value;
        e->next = freeIndex;
        e->hash = index;
    }
    else
    {
        Entry *prev = &t->entries[e->hash];
        while (prev->next != index)
            prev = &t->entries[prev->next];
        if (freeEntry)
        {
            freeEntry->next = next;
            freeEntry->hash = e->hash;
            freeEntry->value = e->value;
        }
        prev->next = freeIndex;
        e->value = *value;
        e->next = -1;
        e->hash = index;
    }
}
