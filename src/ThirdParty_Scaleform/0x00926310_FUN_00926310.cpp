#include <windows.h>

class GMemory {
public:
    static void __stdcall Free(void* ptr);
};

struct GStringData {
    unsigned length;
    int unk4;
    LONG refCount;
};

class GRefCountBaseImpl;
typedef void (__fastcall *RefCountCallback)(GRefCountBaseImpl*, int);
class GRefCountBaseImpl {
public:
    virtual ~GRefCountBaseImpl();
    int unk4;
    RefCountCallback* unk8;

    __forceinline void Release() { unk8[1](this, 0); }
};

struct Entry {
    int next;
    GStringData* key;
    GRefCountBaseImpl* value;
};

struct Table {
    unsigned count;
    unsigned mask;
    Entry entries[1];
};

// Releases each occupied entry's value and string key, then frees the hash table.
// FUNCTION: 0x00926310
void __fastcall FUN_00926310(Table** table)
{
    if (*table) {
        unsigned mask = (*table)->mask;
        for (unsigned i = 0; i <= mask; ++i) {
            Entry* entry = &(*table)->entries[i];
            if (entry->next != -2) {
                GRefCountBaseImpl* value = entry->value;
                if (value)
                    value->Release();
                GStringData* key = entry->key;
                if (InterlockedExchangeAdd(&key->refCount, -1) - 1 == 0)
                    GMemory::Free(key);
                entry->next = -2;
            }
        }
        GMemory::Free(*table);
        *table = 0;
    }
}

