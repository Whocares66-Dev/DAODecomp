#include "gfx/GMemory.h"
#include <windows.h>
struct RCNode
{
    int unk0, unk4;
    LONG refCount;
};
struct RCPtr
{
    RCNode *p;
    void Assign(const RCPtr &);
};
struct Payload
{
    int unk0;
    RCPtr ref;
    unsigned hash;
};
struct Value
{
    int next;
    int unk4;
    RCPtr ref;
    unsigned hash;
    int unk10;
};
struct TableData
{
    unsigned count, mask;
    Value entries[1];
};
struct Pair
{
    Payload *first;
    int *second;
};
Value *__fastcall FUN_009A9CE0(Value *, void *, const Value *);
struct Table
{
    TableData *data;
    void FUN_009AB640(unsigned);
    void FUN_009ABAC0(Pair *, unsigned);
};
// Inserts a pair into a chained hash table.
// FUNCTION: 0x009ABAC0
void Table::FUN_009ABAC0(Pair *pair, volatile unsigned hash)
{
    Value temp;
    *(volatile int *)&temp.next = 0;
    if (!data)
        FUN_009AB640(8);
    else if (data->count * 5 > data->mask * 4 + 4)
        FUN_009AB640(data->mask * 2 + 2);
    TableData *current = data;
    unsigned index = hash;
    index &= current->mask;
    ++current->count;
    TableData *table = data;
    Value *entry = &table->entries[index];
    if (entry->next == -2)
    {
        Payload *p = pair->first;
        RCNode *ref = p->ref.p;
        temp.unk4 = p->unk0;
        InterlockedExchangeAdd(&ref->refCount, 1);
        temp.unk10 = *pair->second;
        temp.hash = p->hash;
        *(volatile int *)&entry->next = -1;
        *(volatile int *)&entry->unk4 = temp.unk4;
        *(RCNode *volatile *)&entry->ref.p = ref;
        InterlockedExchangeAdd(&ref->refCount, 1);
        entry->hash = temp.hash;
        entry->unk10 = temp.unk10;
        if (InterlockedExchangeAdd(&ref->refCount, -1) - 1 == 0)
            GMemory::Free(ref);
    }
    else
    {
        unsigned mask = table->mask;
        unsigned freeIndex = index;
        do
        {
            freeIndex = (freeIndex + 1) & mask;
        } while (table->entries[freeIndex].next != -2);
        unsigned home = entry->hash;
        home &= mask;
        Value *freeEntry = &table->entries[freeIndex];
        if (home == index)
        {
            if (freeEntry)
                FUN_009A9CE0(freeEntry, table, entry);
            Payload *p = pair->first;
            entry->unk4 = p->unk0;
            entry->ref.Assign(p->ref);
            entry->hash = p->hash;
            *(volatile int *)&entry->unk10 = *pair->second;
            *(volatile int *)&entry->next = freeIndex;
        }
        else
        {
            Value *prev = &table->entries[entry->hash & mask];
            while (prev->next != index)
                prev = &table->entries[prev->next];
            if (freeEntry)
                FUN_009A9CE0(freeEntry, table, entry);
            prev->next = freeIndex;
            Payload *p = pair->first;
            entry->unk4 = p->unk0;
            entry->ref.Assign(p->ref);
            entry->hash = p->hash;
            *(volatile int *)&entry->unk10 = *pair->second;
            entry->next = -1;
        }
    }
}
