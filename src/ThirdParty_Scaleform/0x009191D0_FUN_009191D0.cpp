#include <windows.h>
#include <math.h>
#include "GFxResource.h"  // verified class header (tools/adopt.py)
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

struct GMemory { static void* __stdcall Alloc(unsigned); static void __stdcall Free(void*); };
struct StrNode { unsigned length; int unk4; LONG refs; };
struct EntryValue { StrNode* key; int flag; GFxResource* res; };
struct Entry { int hash; EntryValue value; };
struct TableData { int count; unsigned mask; Entry entries[1]; };
struct Table { TableData* data; void FUN_0091A170(EntryValue*, unsigned); void FUN_009191D0(unsigned); };
unsigned __stdcall FUN_0090F100(const unsigned char*, unsigned, unsigned);
void __fastcall FUN_00918E70(Table*);

// Resizes a hash table and transfers its entries.
// FUNCTION: 0x009191D0
void Table::FUN_009191D0(unsigned n) {
    unsigned i = 0;
    if (n <= 0) { FUN_00918E70(this); return; }
    unsigned size;
    if (n < 8) size = 8;
    else {
        float f = (float)log((float)(n-1));
        f = (float)(f / 0.6931471824645996);
        f = (float)(f + 1.0);
        size = 1 << (unsigned)f;
    }
    Table t = {0};
    t.data = (TableData*)GMemory::Alloc(size * 16 + 8);
    t.data->count = 0;
    t.data->mask = size-1;
    for (unsigned j=0; j<size; ++j) t.data->entries[j].hash = -2;
    if (this->data) {
        unsigned mask = this->data->mask; _ReadWriteBarrier(); unsigned count = mask+1;
        do {
            Entry* e = &this->data->entries[i];
            if (e->hash != -2) {
                EntryValue* value = &e->value;
                unsigned length = value->key->length & 0x7fffffff; const unsigned char* text = (const unsigned char*)(value->key+1); unsigned hash = FUN_0090F100(text, length, 0x1505);
                t.FUN_0091A170( value, hash);
                if (!value->flag && value->res) value->res->Release();
                StrNode* key = value->key;
                if (InterlockedExchangeAdd(&key->refs,-1)-1==0) GMemory::Free(key);
                e->hash = -2;
            }
            ++i;
        } while (--count);
        GMemory::Free(this->data);
    }
    this->data = t.data;
    t.data = 0;
    FUN_00918E70(&t);
}


