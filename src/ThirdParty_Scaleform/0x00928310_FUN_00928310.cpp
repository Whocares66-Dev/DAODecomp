#include <windows.h>
class GMemory { public: static void __stdcall Free(void*); };
struct GStringData { unsigned length; int unk4; LONG refCount; unsigned char text[1]; };
struct Obj;
struct ObjVT { void (__fastcall *f0)(Obj*); void (__fastcall *f1)(Obj*, int); };
struct Obj { int unk0, unk4; ObjVT* vt; };
struct Args { GStringData** first; Obj** second; };
struct Target { GStringData* key; Obj* obj; void Assign(Args*);
    __forceinline Target(GStringData* k, Obj* o) : key(k) {
        InterlockedExchangeAdd(&key->refCount, 1);
        if (o) o->vt->f0(o);
        obj = o;
    } };
struct Value { int next; Target data; Value(const Value&); __forceinline Value(int n, GStringData* k, Obj* o) : next(n), data(k, o) {} };
struct Table { unsigned count, mask; Value entries[1]; };
unsigned __stdcall FUN_0090F100(const unsigned char*, unsigned, unsigned);
struct HashTable { Table* table; void FUN_00926F50(unsigned); void FUN_00928310(Args*, unsigned); };
// Inserts an entry into a chained hash table.
// FUNCTION: 0x00928310
void HashTable::FUN_00928310(Args* args, unsigned hash) {
    struct Locals { Value* entry; unsigned mask; } local;
    *(volatile unsigned*)&local.mask = 0;
    if (!table) FUN_00926F50(8);
    else if (table->count * 5 > (table->mask + 1) * 4) FUN_00926F50((table->mask + 1) * 2);
    Table* t = (Table* volatile&)table;
    unsigned index = (volatile unsigned&)hash; index &= t->mask;
    ++t->count;
    local.entry = &table->entries[index];
    if (local.entry->next == -2) {
        GStringData* key = *args->first;
        InterlockedExchangeAdd(&key->refCount, 1);
        Obj** h = args->second;
        if (*h) (*h)->vt->f0(*h);
        Obj* obj = *h;
        local.entry->Value::Value(-1, key, obj);
        if (obj) obj->vt->f1(obj, 0);
        if (InterlockedExchangeAdd(&key->refCount, -1) - 1 == 0) GMemory::Free(key);
    } else {
        unsigned empty = index;
        local.mask = table->mask; unsigned mask = local.mask;
        do { empty = (empty + 1) & mask; } while (table->entries[empty].next != -2);
        Value* dest = &table->entries[empty];
        Target* data = &local.entry->data;
        GStringData* key = data->key;
        unsigned length = key->length & 0x7fffffff;
        const unsigned char* __restrict text = key->text;
        if ((FUN_0090F100(text, length, 0x1505) & local.mask) == index) {
            if (dest) dest->Value::Value(*local.entry);
            data->Assign(args);
            local.entry->next = empty;
        } else {
            unsigned mask2 = table->mask;
            key = data->key;
            length = key->length & 0x7fffffff;
            text = key->text;
            unsigned home = FUN_0090F100(text, length, 0x1505) & mask2;
            Value* prev = &table->entries[home];
            while (prev->next != index) prev = &table->entries[prev->next];
            if (dest) dest->Value::Value(*local.entry);
            prev->next = empty;
            data->Assign(args);
            local.entry->next = -1;
        }
    }
}
