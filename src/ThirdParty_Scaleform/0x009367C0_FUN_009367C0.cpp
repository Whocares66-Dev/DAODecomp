#include <intrin.h>

struct HashObject {
    unsigned link, key, value;
    unsigned FUN_00961670(unsigned mask);
};

struct Table {
    unsigned count, mask;
    HashObject entries[1];
};

struct Holder {
    Table* table;
    void FUN_00935940(unsigned capacity);
    void FUN_009367C0(unsigned* data, unsigned hash);
};

// Inserts a key and value, relocating a colliding entry and repairing its chain.
// FUNCTION: 0x009367C0
void Holder::FUN_009367C0(unsigned* data, unsigned hash) {
    if (!table) {
        FUN_00935940(8);
    } else if (table->count * 5 > (table->mask + 1) * 4) {
        FUN_00935940((table->mask + 1) * 2);
    }

    Table* current = table;
    _ReadWriteBarrier();
    unsigned index = *(volatile unsigned*)&hash;
    index &= current->mask;
    ++current->count;

    Table* storage = table;
    unsigned link = *(volatile unsigned*)&storage->entries[index].link;
    HashObject* entry = &storage->entries[index];
    if (link == (unsigned)-2) {
        entry->link = -1;
        entry->key = data[0];
        entry->value = data[1];
        return;
    }

    unsigned freeIndex = index;
    do {
        freeIndex = (freeIndex + 1) & storage->mask;
    } while (storage->entries[freeIndex].link != (unsigned)-2);

    HashObject* freeEntry = &storage->entries[freeIndex];
    unsigned mask = storage->mask;
    unsigned remaining = 4, occupantHash = 0x1505;
    do {
        occupantHash = occupantHash * 0x1003f + ((unsigned char*)&entry->key)[--remaining];
    } while (remaining > 0);

    if ((occupantHash & mask) == index) {
        if (freeEntry) {
            freeEntry->link = entry->link;
            unsigned key = *(volatile unsigned*)&entry->key;
            freeEntry->key = key;
            unsigned value = entry->value;
            freeEntry->value = value;
        }
        entry->key = data[0];
        entry->value = data[1];
        entry->link = freeIndex;
    } else {
        HashObject* previous = &storage->entries[entry->FUN_00961670(mask)];
        while (previous->link != index) {
            _ReadWriteBarrier();
            previous = &storage->entries[previous->link];
        }
        if (freeEntry) {
            freeEntry->link = entry->link;
            freeEntry->key = entry->key;
            freeEntry->value = entry->value;
        }
        previous->link = freeIndex;
        entry->key = data[0];
        entry->value = data[1];
        entry->link = -1;
    }
}
