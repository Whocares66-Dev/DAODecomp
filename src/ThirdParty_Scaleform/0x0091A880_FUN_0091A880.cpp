#define _interlockedbittestandset sdk_interlockedbittestandset
#define _interlockedbittestandreset sdk_interlockedbittestandreset
#include <windows.h>
#undef _interlockedbittestandset
#undef _interlockedbittestandreset
#include <intrin.h>
#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
#include "GFxResource.h"  // verified class header (tools/adopt.py)
#pragma intrinsic(_ReadWriteBarrier)
class GLock { public: void Lock(); void Unlock(); char data[20]; };


struct ResourceEntry { int type; GFxResource* resource; int unk8, unkC; };
struct HashData { int unk0; unsigned mask; char pad[8]; ResourceEntry entries[1]; };
class HashTable { public: HashData* data; unsigned FUN_009188F0(unsigned*, unsigned); };
struct HashIterator { HashTable* table; unsigned index; };
__forceinline HashIterator Find(HashTable* t, unsigned* key) { HashIterator it; if (t->data) { int i = t->FUN_009188F0(key, (*key >> 8 ^ *key) & t->data->mask); if (i >= 0) { it.table = t; it.index = i; return it; } } it.table = 0; it.index = 0; return it; }
typedef struct { char pad0[0x70]; int unk70; char pad74[0x50]; GLock lock; HashTable table; bool FUN_0091A880(ResourceEntry*, unsigned); } ResourceTable;
// Looks up a resource by key and copies its reference to the output.
// FUNCTION: 0x0091A880
bool ResourceTable::FUN_0091A880(ResourceEntry* out, unsigned key) {
    ResourceTable* locked = 0;
    if (unk70 < 2) { locked = this; lock.Lock(); }
    HashIterator it = Find(&table, &key);
    HashTable* t = it.table; unsigned index = it.index;
    _ReadWriteBarrier();
    if (t && t->data && index <= t->data->mask) {
        ResourceEntry* entry = &t->data->entries[index];
        if (!entry->type && entry->resource) reinterpret_cast<GRefCountBaseImpl*>(entry->resource)->AddRef();
        if (!out->type && out->resource) out->resource->Release();
        out->type = entry->type;
        out->resource = entry->resource;
        if (locked) locked->lock.Unlock();
        return true;
    }
    if (locked) locked->lock.Unlock();
    return false;
}


