#include <windows.h>
#include <math.h>
#include <stddef.h>

class GMemory {
public:
    static void* __stdcall Alloc(unsigned size);
    static void __stdcall Free(void* ptr);
};

struct Ref {
    int unk0, unk4;
    LONG refCount;
};

struct Entry {
    int next;
    unsigned key;
    Ref* value;
};

struct Data {
    unsigned count, mask;
    Entry entries[1];
};

struct Table {
    Data* data;
    void FUN_00918BE0();
    void FUN_0091A2D0(const unsigned* key, unsigned hash);
    void FUN_00919370(unsigned count);
};

// Resizes the hash table, reinserts each occupied entry and releases its old reference.
// FUNCTION: 0x00919370
void Table::FUN_00919370(unsigned count)
{
    if (count <= 0) {
        FUN_00918BE0();
        return;
    }

    unsigned size;
    if (count < 8) {
        size = 8;
    } else {
        float x = (float)log((float)(count - 1));
        x = (float)(x / 0.6931471824645996);
        x = (float)(x + 1.0);
        size = 1U << (unsigned)x;
    }

    Table replacement = {0};
    Data*& table = replacement.data;
    table = (Data*)GMemory::Alloc(size * sizeof(Entry) + offsetof(Data, entries));
    table->count = 0;
    table->mask = size - 1;
    for (unsigned i = 0; i < size; ++i)
        table->entries[i].next = -2;

    if (data) {
        unsigned mask = data->mask;
        for (unsigned i = 0; i <= mask; ++i) {
            Entry* e = &data->entries[i];
            if (e->next != -2) {
                const unsigned char* p = (const unsigned char*)&e->key;
                unsigned j = 4;
                unsigned hash = 0x1505;
                do {
                    hash = hash * 0x1003f + p[--j];
                } while (j > 0);
                replacement.FUN_0091A2D0(&e->key, hash);
                Ref* ref = e->value;
                if (InterlockedExchangeAdd(&ref->refCount, -1) - 1 == 0)
                    GMemory::Free(ref);
                e->next = -2;
            }
        }
        GMemory::Free(data);
    }
    data = table;
    table = 0;
    replacement.FUN_00918BE0();
}
