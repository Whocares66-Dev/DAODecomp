#include "Math/VectorUA4f.h"  // verified class header (tools/adopt.py)
struct Table { int count; unsigned mask; Math::VectorUA4f entries[1]; };
struct HashTable { Table* table; void FUN_009364A0(const unsigned* key); };
// Removes a key from the chained hash table.
// FUNCTION: 0x009364A0
void HashTable::FUN_009364A0(const unsigned* key) {
    Table* t = table;
    if (!t) return;
    unsigned mask = t->mask;
    unsigned hash = *key;
    unsigned current = hash & mask;

    Math::VectorUA4f* entry = &t->entries[current];
    if (reinterpret_cast<int&>(entry->x) == -2 || (reinterpret_cast<int&>(entry->y) & mask) != current) return;
    unsigned index = current;
    int previous = -1;

    while ((reinterpret_cast<int&>(entry->y) & mask) != index || reinterpret_cast<int&>(entry->y) != hash) {
        previous = current;
        current = reinterpret_cast<int&>(entry->x);
        if (current == -1) return;
        entry = &t->entries[current];
    }
    if (index == current) {
        if (reinterpret_cast<int&>(entry->x) != -1) {
            Math::VectorUA4f* src = &t->entries[reinterpret_cast<int&>(entry->x)];
            reinterpret_cast<int&>(entry->x) = -2;
            entry->VectorUA4f::VectorUA4f(src);
            entry = src;
        }
    } else {
        reinterpret_cast<int&>(t->entries[previous].x) = reinterpret_cast<int&>(entry->x);
    }
    reinterpret_cast<int&>(entry->x) = -2;
    --table->count;
}



