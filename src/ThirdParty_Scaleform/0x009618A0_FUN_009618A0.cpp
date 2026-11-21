#include <new>

struct Value {
    unsigned short key, value;
    __forceinline Value(const Value& p) : key(p.key), value(p.value) {}
};

struct Entry {
    int next;
    Value data;

    __forceinline Entry(int n, const Value& p) : next(n), data(p) {}
};

struct Table {
    unsigned count, mask;
    Entry entries[1];
};

typedef struct {
    Table *table;
    void FUN_00960CE0(unsigned);
    void FUN_009618A0(const Value&, unsigned);
} HashTable;

// Inserts a pair into a chained hash table.
// FUNCTION: 0x009618A0
void HashTable::FUN_009618A0(const Value& pair, unsigned hash)
{
    if (!table) {
        FUN_00960CE0(8);
    } else if (table->count * 5 > (table->mask + 1) * 4) {
        FUN_00960CE0((table->mask + 1) * 2);
    }

    hash &= table->mask;
    ++table->count;

    Entry& slot = table->entries[hash];
    int next = slot.next;
    if (next == -2) {
        slot.next = -1;
        slot.data.Value::Value(pair);
        return;
    }

    unsigned empty = hash;
    do {
        empty = (empty + 1) & table->mask;
    } while (table->entries[empty].next != -2);

    Entry *dest = &table->entries[empty];
    unsigned home = slot.data.key & table->mask;
    if (home == hash) {
        new (dest) Entry(next, slot.data);
        slot.data = pair;
        slot.next = empty;
    } else {
        Entry *prev = &table->entries[home];
        while (prev->next != hash) {
            prev = &table->entries[prev->next];
        }

        new (dest) Entry(next, slot.data);
        prev->next = empty;
        slot.data = pair;
        slot.next = -1;
    }
}

