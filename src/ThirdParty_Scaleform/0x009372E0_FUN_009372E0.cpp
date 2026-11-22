#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)

struct GASStringNode {
    int unk0[3];
    int refs;
    unsigned hash;

    void FUN_009802B0();
};

struct GASString {
    GASStringNode* node;

    __forceinline void Assign(const GASString& source) {
        GASStringNode* replacement = source.node;
        ++replacement->refs;
        _ReadWriteBarrier();
        if (--node->refs == 0)
            node->FUN_009802B0();
        node = replacement;
        _ReadWriteBarrier();
    }
};

struct State;
void __fastcall FUN_00980BF0(State*);

struct Object;
struct GASValue {
    Object* unk0;
    Object* unk4;
    unsigned char unk8;

    void FUN_00980E00(const GASValue* source, unsigned char flags);
    void FUN_00980E50(const GASValue& source);
};

struct Pair {
    const GASString& key;
    const GASValue& value;
};

struct Entry {
    unsigned next;
    GASString key;
    GASValue value;

    static __forceinline void CopyToFreeSlot(Entry* dest, const Entry* source) {
        const unsigned nextLink = dest ? static_cast<const volatile Entry*>(source)->next : static_cast<unsigned>(-1);
        if (dest) {
            dest->next = nextLink;
            _ReadWriteBarrier();
            dest->key.node = static_cast<const volatile Entry*>(source)->key.node;
            ++dest->key.node->refs;
            _ReadWriteBarrier();
            dest->value.FUN_00980E00(&source->value, 0);
        }
    }
};

struct Table {
    unsigned count;
    unsigned mask;
    Entry entries[1];
};

struct Holder {
    Table* table;
    void FUN_00936340(unsigned capacity);
    void FUN_009372E0(const Pair& pair, unsigned hash);
};

// Inserts a string and value, relocating the occupant and repairing its chain on collision.
// FUNCTION: 0x009372E0
void Holder::FUN_009372E0(const Pair& pair, unsigned hash) {
    Entry temp;
    (volatile unsigned&)temp.next = 0;
    if (!table)
        FUN_00936340(8);
    else if (table->count * 5 > table->mask * 4 + 4)
        FUN_00936340(table->mask * 2 + 2);

    Table* header = table;
    _ReadWriteBarrier();
    unsigned index = (volatile unsigned&)hash;
    index &= header->mask;
    ++header->count;

    Table* storage = table;
    Entry* __restrict entry = &storage->entries[index];
    _ReadWriteBarrier();
    unsigned link = ((volatile Entry*)entry)->next;
    _ReadWriteBarrier();
    if (link == 0xfffffffe) {
        temp.key.node = pair.key.node;
        ++temp.key.node->refs;
        temp.value.FUN_00980E00(&pair.value, 0);

        GASStringNode* node = temp.key.node;
        entry->next = -1;
        _ReadWriteBarrier();
        ((volatile Entry*)entry)->key.node = node;
        ++(volatile int&)node->refs;
        entry->value.FUN_00980E00(&temp.value, 0);

        FUN_00980BF0((State*)&temp.value);
        GASStringNode* retained = temp.key.node;
        --retained->refs;
        if (retained->refs == 0)
            retained->FUN_009802B0();
    } else {
        unsigned mask = storage->mask;
        unsigned freeIndex = index;
        do {
            freeIndex = (freeIndex + 1) & mask;
        } while (storage->entries[freeIndex].next != 0xfffffffe);

        Entry* dest = &storage->entries[freeIndex];
        unsigned home = entry->key.node->hash & mask;
        if (home == index) {
            Entry::CopyToFreeSlot(dest, entry);
            entry->key.Assign(pair.key);
            entry->value.FUN_00980E50(pair.value);
            entry->next = freeIndex;
        } else {
            Entry* prev = &storage->entries[entry->key.node->hash & mask];
            while (prev->next != index)
                prev = &storage->entries[prev->next];
            Entry::CopyToFreeSlot(dest, entry);
            prev->next = freeIndex;
            entry->key.Assign(pair.key);
            entry->value.FUN_00980E50(pair.value);
            entry->next = -1;
        }
    }
}
