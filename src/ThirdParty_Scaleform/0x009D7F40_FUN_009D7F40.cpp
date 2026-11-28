#include <string.h>
#include <new>
struct Value
{
    int a, b, c;
    Value(const Value &x)
    {
        memcpy((void *)this, &x, sizeof(Value));
    }
};
struct Entry
{
    int next;
    unsigned hash;
    Value value;
};
struct TableData
{
    unsigned count, mask;
    Entry entries[1];
};
struct Table
{
    TableData *data;
    void FUN_009D8420(unsigned);
    void FUN_009D7F40(const Value *, unsigned);
};
// Inserts a three-word value into a chained hash table.
// FUNCTION: 0x009D7F40
void Table::FUN_009D7F40(const Value *value, unsigned hash)
{
    TableData *t = data;
    if (!t)
        FUN_009D8420(8);
    else if (t->count * 5 > (*(volatile unsigned *)&t->mask) * 4 + 4)
        FUN_009D8420(t->mask * 2 + 2);
    t = data;
    unsigned index = *(volatile unsigned *)&hash;
    index &= t->mask;
    ++t->count;
    t = data;
    Entry *e = &t->entries[index];
    int next = e->next;
    if (next == -2)
    {
        e->next = -1;
        e->value = *value;
        e->hash = index;
        return;
    }
    unsigned freeIndex = index;
    do
    {
        freeIndex = (freeIndex + 1) & t->mask;
    } while (t->entries[freeIndex].next != -2);
    unsigned oldHash = e->hash;
    Entry *dst = &t->entries[freeIndex];
    if (oldHash == index)
    {
        new (dst) Entry(*e);
        e->value = *value;
        e->next = freeIndex;
        e->hash = index;
        return;
    }
    {
        Entry *prev = &t->entries[oldHash];
        while (prev->next != index)
        {
            unsigned n = prev->next;
            prev = &t->entries[n];
        }
        new (dst) Entry(*e);
        prev->next = freeIndex;
        e->value = *value;
        e->next = -1;
        e->hash = index;
        return;
    }
}
