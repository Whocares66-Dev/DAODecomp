#include <windows.h>
#include <math.h>
#include <stddef.h>

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

struct Ref {
    int unk0, unk4;
    LONG refs;
};

struct Payload {
    int unk0;
    Ref* ref;
    unsigned hash;
    int unkC;
};

struct Entry {
    int next;
    Payload payload;
};

struct TableData {
    unsigned count, mask;
    Entry entries[1];
};

class GMemory {
public:
    static void* __stdcall Alloc(unsigned size);
    static void __stdcall Free(void* ptr);
};

void __fastcall FUN_009AA970(TableData**);

struct Table {
    TableData* data;
    void FUN_009AB640(unsigned size);
    void FUN_009AB8E0(const Payload& payload, unsigned hash);
};

// Resizes the hash table and reinserts occupied entries using their stored hashes.
// FUNCTION: 0x009AB640
void Table::FUN_009AB640(unsigned size)
{
    if (size <= 0u) {
        FUN_009AA970(&data);
        return;
    }

    unsigned capacity;
    if (size < 8) {
        capacity = 8;
    } else {
        float exponent = (float)log((float)(size - 1));
        exponent = (float)(exponent / 0.6931471824645996);
        exponent = (float)(exponent + 1.0);
        capacity = 1u << (unsigned)exponent;
    }

    Table replacement = {0};
    TableData*& newTable = replacement.data;
    newTable = (TableData*)GMemory::Alloc(capacity * sizeof(Entry) + offsetof(TableData, entries));
    newTable->count = 0;
    newTable->mask = capacity - 1;
    for (unsigned i = 0; i < capacity; ++i) {
        newTable->entries[i].next = -2;
    }

    if (data) {
        unsigned mask = data->mask;
        for (unsigned i = 0; i <= mask; ++i) {
            Entry* entry = &data->entries[i];
            if (entry->next != -2) {
                const Payload& payload = entry->payload;
                unsigned hash = payload.hash;
                replacement.FUN_009AB8E0(payload, hash);
                Ref* ref = entry->payload.ref;
                if (InterlockedExchangeAdd(&ref->refs, -1) - 1 == 0) {
                    GMemory::Free(ref);
                }
                entry->next = -2;
            }
        }
        GMemory::Free(data);
    }

    data = newTable;
    _ReadWriteBarrier();
    newTable = 0;
    FUN_009AA970(&newTable);
}

