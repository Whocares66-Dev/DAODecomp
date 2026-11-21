#include <math.h>

struct Value {
    int unk0;
    unsigned unk4;
    int unk8;
};

struct Entry {
    int next;
    unsigned hash;
    Value value;
};

struct TableData {
    unsigned count;
    unsigned mask;
    Entry entries[1];
};

struct Table {
    TableData* data;
    void FUN_009D7F40(const Value* value, unsigned hash);
    void FUN_009D8420(unsigned requested);
};

class GMemory {
public:
    static void* __stdcall Alloc(unsigned size);
    static void __stdcall Free(void* ptr);
};

void __fastcall FUN_009D78F0(Table* table);

__forceinline void Initialize(Table& table, unsigned capacity)
{
    table.data = static_cast<TableData*>(GMemory::Alloc(8 + capacity * sizeof(Entry)));
    table.data->count = 0;
    table.data->mask = capacity - 1;
    if (capacity > 0U) {
        unsigned i = 0;
        do {
            table.data->entries[i++].next = -2;
        } while (--capacity);
    }
}

__forceinline void Transfer(Table& table, const Value& value)
{
    table.FUN_009D7F40(&value, value.unk4);
}

// Reallocates the hash table and reinserts each occupied entry.
// FUNCTION: 0x009D8420
void Table::FUN_009D8420(unsigned requested)
{
    if (requested <= 0U) {
        FUN_009D78F0(this);
        return;
    }

    unsigned capacity;
    if (requested < 8) {
        capacity = 8;
    } else {
        float exponent = static_cast<float>(log(static_cast<float>(requested - 1)));
        exponent = static_cast<float>(exponent / 0.6931471824645996);
        exponent = static_cast<float>(exponent + 1.0);
        capacity = 1U << static_cast<unsigned>(exponent);
    }

    Table replacement = {0};
    Initialize(replacement, capacity);
    if (data) {
        unsigned mask = data->mask;
        for (unsigned i = 0; i <= mask; ++i) {
            Entry* entry = &data->entries[i];
            if (entry->next != -2) {
                Transfer(replacement, entry->value);
                entry->next = -2;
            }
        }
        GMemory::Free(data);
    }
    data = replacement.data;
}
