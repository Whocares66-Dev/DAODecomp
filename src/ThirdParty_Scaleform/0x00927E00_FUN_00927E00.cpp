#include <windows.h>
struct GStringData { unsigned length; int unk4; LONG refCount; unsigned char text[1]; };
struct Callback;
struct CallbackTable { void (__thiscall *addRef)(Callback*); };
struct Callback { int unk0, unk4; CallbackTable* unk8; };
struct RCPtr { GStringData* p; Callback* unk4; RCPtr& FUN_009201F0(const RCPtr&); };
struct Value { int next; RCPtr data; Value(const Value&); };
struct Table { unsigned count, mask; Value entries[1]; };
struct HashTable { Table* table; void FUN_00926F50(unsigned); void FUN_00927E00(const RCPtr*, unsigned); };
unsigned __stdcall FUN_0090F100(const unsigned char*, unsigned, unsigned);
// Inserts a key and value into the hash table, relocating a colliding entry when needed.
// FUNCTION: 0x00927E00
void HashTable::FUN_00927E00(const RCPtr* pair, unsigned hash) {
    if (!table) FUN_00926F50(8);
    else if (table->count * 5 > table->mask * 4 + 4) FUN_00926F50(table->mask * 2 + 2);
    Table* current = (Table* const volatile&)table;
    unsigned index = (const volatile unsigned&)hash;
    index &= current->mask;
    ++current->count;
    Value* original = &table->entries[index];
    if (original->next == -2) {
        original->next = -1;
        GStringData* source = pair->p;
        original->data.p = source;
        InterlockedExchangeAdd(&source->refCount, 1);
        Callback* callback = pair->unk4;
        if (callback) callback->unk8->addRef(callback);
        original->data.unk4 = pair->unk4;
        return;
    }
    Value* entry = original;
    unsigned freeIndex = index;
    unsigned mask = table->mask;
    do { freeIndex = (freeIndex + 1) & mask; } while (table->entries[freeIndex].next != -2);
    hash = (unsigned)&table->entries[freeIndex];
    RCPtr* data = &entry->data;
    GStringData* key = data->p;
    unsigned length = key->length & 0x7fffffff;
    const unsigned char* __restrict text = key->text;
    if ((FUN_0090F100(text, length, 0x1505) & mask) == index) {
        if (hash) ((Value*)hash)->Value::Value(*original);
        data->FUN_009201F0(*pair);
        entry->next = freeIndex;
    } else {
        unsigned m = this->table->mask;
        key = data->p;
        length = key->length & 0x7fffffff;
        text = key->text;
        unsigned h = FUN_0090F100(text, length, 0x1505) & m;
        entry = &table->entries[h];
        while (entry->next != index) entry = &table->entries[entry->next];
        if (hash) ((Value*)hash)->Value::Value(*original);
        entry->next = freeIndex;
        data->FUN_009201F0(*pair);
        original->next = -1;
    }
}

