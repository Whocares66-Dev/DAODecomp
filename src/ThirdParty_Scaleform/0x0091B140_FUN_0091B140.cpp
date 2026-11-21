#include <windows.h>
#include <new>
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
#include "GFxResource.h"
namespace GMemory { void __stdcall Free(void*); }
unsigned __stdcall FUN_0090F100(const unsigned char*, unsigned, unsigned);
struct Input;
struct StringData { unsigned size; int unk4; LONG refs; unsigned char text[1]; __forceinline unsigned Hash() const { unsigned length = size & 0x7fffffff; return FUN_0090F100(text,length,0x1505); } };
struct Source { StringData* str; int type; GFxResource* resource; };
struct Result { StringData* str; int type; GFxResource* resource; void FUN_00918110(Input*); };
Result* __fastcall FUN_00918110(Result*, void*, Input*);
struct ResourcePair { StringData* str; int type; GFxResource* resource; void FUN_009174D0(const Input&); };
struct Value { int next; ResourcePair pair; Value(const Value&); void* FUN_00918840(Result*, int); };
struct TableData { unsigned count; unsigned mask; Value entries[1]; };
struct Table { TableData* data; void FUN_009191D0(unsigned); void FUN_0091B140(Input*, unsigned); };
// Inserts a resource pair into the hash table, relocating a displaced entry when necessary.
// FUNCTION: 0x0091B140
void Table::FUN_0091B140(Input* input, unsigned hash) {
    struct { Value* target; unsigned mask; } local;
    (volatile unsigned&)local.mask = 0;
    if (!data) FUN_009191D0(8);
    else if (data->count * 5 > data->mask * 4 + 4) FUN_009191D0(data->mask * 2 + 2);
    TableData* current = data;
    _ReadWriteBarrier();
    unsigned index = (volatile unsigned&)hash;
    index &= current->mask;
    _ReadWriteBarrier();
    ++current->count;
    Value* entry = &data->entries[index];
    if (entry->next == -2) {

        Result result;
        result.FUN_00918110(input);
        entry->FUN_00918840(&result, -1);
        if (!result.type && result.resource) result.resource->Release();
        StringData* str = result.str;
        _ReadWriteBarrier();
        if (InterlockedExchangeAdd(&str->refs, -1) - 1 == 0) GMemory::Free(str);
    } else {
        unsigned vacant = index;
        local.mask = data->mask;
        do { vacant = (vacant + 1) & local.mask; } while (data->entries[vacant].next != -2);
        local.target = &data->entries[vacant];
        ResourcePair* pair = &entry->pair;
        unsigned length = pair->str->size & 0x7fffffff;
        const unsigned char* text = pair->str->text;
        unsigned h = FUN_0090F100(text, length, 0x1505);
        if ((h & local.mask) == index) {
            if (local.target) local.target->Value::Value(*entry);
            pair->FUN_009174D0(*input);
            entry->next = vacant;
        } else {
            local.mask = data->mask;
            length = pair->str->size & 0x7fffffff;
            text = pair->str->text;
            unsigned slot = FUN_0090F100(text, length, 0x1505) & local.mask;
            Value* prev = &data->entries[slot];
            while (prev->next != index) prev = &data->entries[prev->next];
            if (local.target) local.target->Value::Value(*entry);
            prev->next = vacant;
            pair->FUN_009174D0(*input);
            entry->next = -1;
        }
    }
}



