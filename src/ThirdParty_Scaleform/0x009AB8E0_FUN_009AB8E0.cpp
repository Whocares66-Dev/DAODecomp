#include <windows.h>
struct RCNode { int unk0, unk4; volatile LONG refCount; };
struct RCPtr { RCNode* p; void Assign(const RCPtr&); };
struct Value { unsigned unk0; int unk4; RCPtr unk8; unsigned unkC; int unk10; Value* FUN_009A9CE0(const Value*); };
struct Data { unsigned count, mask; Value entries[1]; };
struct Input { int unk0; RCPtr unk4; unsigned unk8; int unkC; };
struct Table { Data* table; void FUN_009AB640(unsigned); void FUN_009AB8E0(const Input*, volatile unsigned); };
// Inserts a value into a chained hash table.
// FUNCTION: 0x009AB8E0
void Table::FUN_009AB8E0(const Input* input, volatile unsigned hash) {
    if (!table) FUN_009AB640(8);
    else if (table->count * 5 > (table->mask + 1) * 4) FUN_009AB640((table->mask + 1) * 2);
    Data* initial = table;
    unsigned index = hash; index &= initial->mask;
    ++initial->count;
    Data* data = table;
    Value* entry = &data->entries[index];
    if (entry->unk0 == 0xfffffffe) {
        entry->unk0 = 0xffffffff;
        entry->unk4 = input->unk0;
        entry->unk8.p = input->unk4.p;
        InterlockedExchangeAdd(&entry->unk8.p->refCount, 1);
        entry->unkC = input->unk8;
        entry->unk10 = input->unkC;
        return;
    }
    unsigned next = index;
    do { next = (next + 1) & data->mask; } while (data->entries[next].unk0 != 0xfffffffe);
    unsigned home = entry->unkC & data->mask;
    Value* dest = &data->entries[next];
    if (home == index) {
        if (dest) dest->FUN_009A9CE0(entry);
        entry->unk4 = input->unk0;
        entry->unk8.Assign(input->unk4);
        entry->unkC = input->unk8;
        entry->unk10 = input->unkC;
        (volatile unsigned&)entry->unk0 = next;
    } else {
        Value* prev = &data->entries[entry->unkC & data->mask];
        while (prev->unk0 != index) prev = &data->entries[prev->unk0];
        if (dest) dest->FUN_009A9CE0(entry);
        prev->unk0 = next;
        entry->unk4 = input->unk0;
        entry->unk8.Assign(input->unk4);
        entry->unkC = input->unk8;
        entry->unk10 = input->unkC;
        (volatile unsigned&)entry->unk0 = 0xffffffff;
    }
}
