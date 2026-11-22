#include <intrin.h>
struct RefObj {
    int pad0[3];
    int refs;
    unsigned hash;
    void FUN_009802B0();
};

struct Object;
struct GASValue {
    Object* unk0;
    Object* unk4;
    unsigned char unk8;

    void FUN_00980E00(const GASValue*, unsigned char);
    void FUN_00980E50(const GASValue&);
};

struct Pair {
    RefObj* key;
    GASValue value;

    __forceinline void Assign(const Pair& other) {
        RefObj* incoming = other.key;
        ++incoming->refs;
        RefObj* old = key;
        if (--old->refs == 0)
            old->FUN_009802B0();
        key = incoming;
        value.FUN_00980E50(other.value);
    }
};

struct Entry {
    int next;
    Pair data;

    __forceinline unsigned Home(unsigned mask) const {
        return data.key->hash & mask;
    }
};

struct Table {
    unsigned count, mask;
    Entry entries[1];
};

struct Buffer {
    Table* table;
    void FUN_00936610();
    void FUN_00934F30(const Pair&, unsigned);
};

// Inserts an entry into a chained hash table, relocating an existing entry when needed.
// FUNCTION: 0x00934F30
void Buffer::FUN_00934F30(const Pair& pair, unsigned hash) {
    FUN_00936610();
    Table* initialTable = table;
    unsigned index = static_cast<volatile unsigned&>(hash);
    index &= initialTable->mask;
    ++initialTable->count;
    Table* t = table;
    Entry* slot = &t->entries[index];
    int initialNext = slot->next;
    _ReadWriteBarrier();
    if (initialNext == -2) {
        slot->next = -1;
        slot->data.key = pair.key;
        ++slot->data.key->refs;
        slot->data.value.FUN_00980E00(&pair.value, 0);
        return;
    }
    unsigned mask = t->mask;
    unsigned freeIndex = index;
    do {
        freeIndex = (freeIndex + 1) & mask;
    } while (t->entries[freeIndex].next != -2);
    Entry* freeSlot = &t->entries[freeIndex];
    if (slot->Home(mask) == index) {
        int link = freeSlot ? static_cast<const volatile Entry*>(slot)->next : -1;
        if (freeSlot) {
            freeSlot->next = link;
            freeSlot->data.key = slot->data.key;
            ++freeSlot->data.key->refs;
            _ReadWriteBarrier();
            freeSlot->data.value.FUN_00980E00(&slot->data.value, 0);
        }
        slot->data.Assign(pair);
        slot->next = freeIndex;
    } else {
        Entry* prev = &t->entries[slot->Home(mask)];
        while (prev->next != index)
            prev = &t->entries[static_cast<volatile Entry*>(prev)->next];
        int link = freeSlot ? static_cast<const volatile Entry*>(slot)->next : -1;
        if (freeSlot) {
            freeSlot->next = link;
            freeSlot->data.key = slot->data.key;
            ++freeSlot->data.key->refs;
            freeSlot->data.value.FUN_00980E00(&slot->data.value, 0);
        }
        prev->next = freeIndex;
        _ReadWriteBarrier();
        slot->data.Assign(pair);
        slot->next = -1;
    }
}
