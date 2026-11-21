#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
struct StrNode { unsigned length; int unk4; int refs; };
struct RCPtr { StrNode* key; int unk4; void* unk8; RCPtr& FUN_00917520(const RCPtr&); };
struct Value { int unk0; RCPtr value; Value(const Value&); };
struct Source { StrNode* key; int unk4; void* unk8; };
struct Context { int unk0; RCPtr value; void* FUN_00918840(Source*, int); };
struct TableData { unsigned count, mask; Value entries[1]; };
struct Table { TableData* data; void FUN_009191D0(unsigned); void FUN_0091A170(Source*, unsigned); };
unsigned __stdcall FUN_0090F100(const unsigned char*, unsigned, unsigned);
// Inserts a value into the hash table, relocating an existing entry if necessary.
// FUNCTION: 0x0091A170
void Table::FUN_0091A170(Source* src, unsigned hash) {
    if (!data) FUN_009191D0(8);
    else if (data->count * 5 > data->mask * 4 + 4) FUN_009191D0(data->mask * 2 + 2);
    TableData* current = data;
    _ReadWriteBarrier();
    unsigned index = *(volatile unsigned*)&hash;
    index &= current->mask;
    _ReadWriteBarrier();
    ++current->count;
    Value* entry = &data->entries[index];
    if (entry->unk0 == -2) { ((Context*)entry)->FUN_00918840(src, -1); return; }
    struct { Value* dest; unsigned mask; } local;
    unsigned next = index;
    local.mask = data->mask;
    do { next = (next + 1) & local.mask; } while (data->entries[next].unk0 != -2);
    local.dest = &data->entries[next];
    RCPtr* value = &entry->value;
    unsigned length = value->key->length & 0x7fffffff;
    const unsigned char* text = (const unsigned char*)(value->key + 1);
    unsigned h = FUN_0090F100(text, length, 0x1505);
    if ((h & local.mask) == index) {
        if (local.dest) local.dest->Value::Value(*entry);
        value->FUN_00917520(*(RCPtr*)src);
        entry->unk0 = next;
    } else {
        local.mask = data->mask;
        length = value->key->length & 0x7fffffff;
        text = (const unsigned char*)(value->key + 1);
        h = FUN_0090F100(text, length, 0x1505);
        Value* prev = &data->entries[h & local.mask];
        while (prev->unk0 != index) prev = &data->entries[prev->unk0];
        if (local.dest) local.dest->Value::Value(*entry);
        prev->unk0 = next;
        value->FUN_00917520(*(RCPtr*)src);
        entry->unk0 = -1;
    }
}
