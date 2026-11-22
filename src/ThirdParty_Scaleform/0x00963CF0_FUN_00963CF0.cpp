#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
#include "GFxResource.h"  // verified class header (tools/adopt.py)


struct ResourceValue { int unk0; GFxResource* unk4; };
struct HashEntry { unsigned next; unsigned value; ResourceValue resource; };
struct HashTableData { unsigned unk0; unsigned mask; HashEntry entries[1]; };
struct HashArg { const unsigned* key; ResourceValue* value; };
struct HashTable {
    HashTableData* data;
    unsigned FUN_00961B90(const unsigned* const*, unsigned) const;
    void FUN_00963600(HashArg*, unsigned);
    void FUN_00963CF0(HashArg*);
};
// Inserts or replaces a resource value for a hashed key.
// FUNCTION: 0x00963CF0
void HashTable::FUN_00963CF0(HashArg* arg)
{
    unsigned count = 4;
    const unsigned* key = arg->key;
    unsigned hash = 0x1505;
    const unsigned char* bytes = reinterpret_cast<const unsigned char*>(key);
    do { hash = hash * 0x1003f + bytes[--count]; } while (count > 0);
    HashTableData* table = data;
    if (table) {
        int index = FUN_00961B90(&arg->key, table->mask & hash);
        if (index >= 0) {
            unsigned* entry = &table->entries[index].value;
            entry[0] = *key;
            ResourceValue* value = arg->value;
            if (value->unk0 == 0 && value->unk4) reinterpret_cast<GRefCountBaseImpl*>(value->unk4)->AddRef();
            if (((ResourceValue*)(entry + 1))->unk0 == 0 && ((ResourceValue*)(entry + 1))->unk4) ((ResourceValue*)(entry + 1))->unk4->Release();
            ((ResourceValue*)(entry + 1))->unk0 = value->unk0;
            ((ResourceValue*)(entry + 1))->unk4 = value->unk4;
            return;
        }
    }
    FUN_00963600(arg, hash);
}


