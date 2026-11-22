#include <intrin.h>
#include <new>

struct Key {
    unsigned a;
    unsigned short b;
    unsigned char c, d;

    __forceinline unsigned Hash() const {
        return unsigned(d) ^ unsigned(c) ^ unsigned(b) ^ (a >> 6) ^ a;
    }
};

struct Value {
    Key key;
    unsigned data;
};

struct Entry {
    int next;
    Value value;

    __forceinline Entry(const Entry& o) {
        int oldNext = o.next;
        _ReadWriteBarrier();
        next = oldNext;
        value = o.value;
    }
    __forceinline unsigned Hash() const { return value.key.Hash(); }
    __forceinline void SetValue(const Value& v) { value = v; }
};

struct Table {
    unsigned count, mask;
    Entry entries[1];
};

class ScaleformOwner {
public:
    Table* table;
    void FUN_00973660(unsigned);
    void FUN_00973C70(const Value&, unsigned);
};

// Inserts a hashed entry, moving the displaced entry and fixing its chain when the home slot is occupied.
// FUNCTION: 0x00973C70
void ScaleformOwner::FUN_00973C70(const Value& value, unsigned hash) {
    if (!table) {
        FUN_00973660(8);
    } else if (table->count * 5 > table->mask * 4 + 4) {
        FUN_00973660(table->mask * 2 + 2);
    }

    Table* initial = table;
    ++((volatile unsigned&)initial->count);
    unsigned index = (volatile unsigned&)hash;
    _ReadWriteBarrier();
    index &= initial->mask;

    Table* t = table;
    Entry* e = &t->entries[index];
    int next = e->next;
    _ReadWriteBarrier();
    if (next == -2) {
        e->next = -1;
        e->SetValue(value);
        return;
    }

    unsigned freeIndex = index;
    unsigned mask = (volatile unsigned&)t->mask;
    do {
        freeIndex = (freeIndex + 1) & mask;
    } while (t->entries[freeIndex].next != -2);

    Entry* freeEntry = &t->entries[freeIndex];
    if ((e->Hash() & t->mask) == index) {
        new (freeEntry) Entry(*e);
        e->SetValue(value);
        e->next = freeIndex;
    } else {
        Entry* prev = &t->entries[e->Hash() & t->mask];
        while (prev->next != index) {
            prev = &t->entries[prev->next];
        }
        new (freeEntry) Entry(*e);
        prev->next = freeIndex;
        e->SetValue(value);
        e->next = -1;
    }
}
