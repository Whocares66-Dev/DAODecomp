#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
#include <string.h>

struct Pair {
    unsigned key;
    float value;
};

struct HashObject {
    unsigned next;
    Pair pair;
    unsigned FUN_00961670(unsigned mask);
};

struct Table {
    unsigned count;
    unsigned mask;
    HashObject entries[1];
};

struct Holder {
    Table* table;
    void FUN_009616A0(unsigned capacity);
    void FUN_00961F30(const Pair& pair, unsigned hash);
};

// Inserts a key and value, relocating an occupied entry and repairing its collision chain.
// FUNCTION: 0x00961F30
void Holder::FUN_00961F30(const Pair& pair, unsigned hash) {
    if (!table) {
        FUN_009616A0(8);
    } else if (table->count * 5 > table->mask * 4 + 4) {
        FUN_009616A0(table->mask * 2 + 2);
    }

    Table* current = (Table* volatile&)table;
    unsigned index = (volatile unsigned&)hash;
    index &= current->mask;
    ++current->count;

    Table* t = table;
    HashObject* entry = &t->entries[index];
    unsigned next = (volatile unsigned&)entry->next;
    if (next == 0xfffffffe) {
        entry->next = -1;
        entry->pair.key = pair.key;
        entry->pair.value = pair.value;
        return;
    }

    unsigned freeIndex = index;
    do {
        freeIndex = (freeIndex + 1) & t->mask;
    } while (t->entries[freeIndex].next != 0xfffffffe);
    HashObject* freeEntry = &t->entries[freeIndex];

    unsigned mask = t->mask;
    unsigned i = sizeof(entry->pair.key);
    unsigned h = 0x1505;
    do {
        unsigned byte = reinterpret_cast<const unsigned char*>(&entry->pair.key)[i - 1];
        --i;
        h = h * 0x1003f + byte;
    } while (i > 0);

    if ((h & mask) == index) {
        if (freeEntry) {
            unsigned previous = entry->next;
            _ReadWriteBarrier();
            freeEntry->next = previous;
            unsigned key = entry->pair.key;
            _ReadWriteBarrier();
            freeEntry->pair.key = key;
            freeEntry->pair.value = entry->pair.value;
        }
        entry->pair = pair;
        entry->next = freeIndex;
    } else {
        unsigned other = entry->FUN_00961670(mask);
        HashObject* prev = &t->entries[other];
        while (prev->next != index) {
            prev = &t->entries[prev->next];
        }
        if (freeEntry) {
            memcpy(freeEntry, entry, 8);
            freeEntry->pair.value = entry->pair.value;
        }
        prev->next = freeIndex;
        entry->pair = pair;
        entry->next = -1;
    }
}

