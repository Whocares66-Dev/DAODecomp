#include <stddef.h>
#include <windows.h>
#include <math.h>

class GMemory {
public:
    static void* __stdcall Alloc(unsigned);
    static void __stdcall Free(void*);
};

struct RCNode { unsigned length, unk4; LONG refs; };
struct RCPtr { RCNode* p; };
struct Entry { int next; unsigned hash; RCPtr value; };
struct Table { unsigned count, mask; Entry entries[1]; };

struct Object {
    Table* table;
    void FUN_00919680(unsigned size);
    void FUN_0091B670(const RCPtr& value);
    void FUN_00918BE0();
};

// Resizes the table and transfers its occupied entries.
// FUNCTION: 0x00919680
void Object::FUN_00919680(unsigned size)
{
    if (size <= 0U) {
        FUN_00918BE0();
        return;
    }

    unsigned capacity;
    if (size < 8) {
        capacity = 8;
    } else {
        float v = (float)log((float)(size - 1));
        v = (float)(v / 0.6931471824645996);
        v = (float)(v + 1.0);
        capacity = 1U << (unsigned)v;
    }

    Object replacement = {0};
    Table*& newTable = replacement.table;
    newTable = (Table*)GMemory::Alloc(capacity * sizeof(Entry) + offsetof(Table, entries));
    newTable->count = 0;
    newTable->mask = capacity - 1;
    for (unsigned j = 0; j < capacity; ++j) {
        newTable->entries[j].next = -2;
    }

    if (table) {
        unsigned mask = table->mask;
        for (unsigned index = 0; index <= mask; ++index) {
            Entry* entry = &table->entries[index];
            if (entry->next != -2) {
                replacement.FUN_0091B670(entry->value);
                RCNode* obj = entry->value.p;
                LONG previous = InterlockedExchangeAdd(&obj->refs, -1);
                if (--previous == 0) {
                    GMemory::Free(obj);
                }
                entry->next = -2;
            }
        }
        GMemory::Free(table);
    }

    table = newTable;
    newTable = 0;
    replacement.FUN_00918BE0();
}
