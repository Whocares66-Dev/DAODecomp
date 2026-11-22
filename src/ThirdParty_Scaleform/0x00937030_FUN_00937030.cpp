#include <intrin.h>

class GASAsFunctionObject;

// Caller 0x0093DF70 supplies both fields by reference.
struct HashPair {
    GASAsFunctionObject* const& key;
    const unsigned& value;
};

__forceinline void* operator new(unsigned, void* address) throw() {
    return address;
}

struct HashObject {
    int next;
    GASAsFunctionObject* key;
    unsigned value;

    __forceinline HashObject(const HashObject& other) throw()
        : next(other.next), key(other.key), value(other.value) {}

    unsigned FUN_00961670(unsigned mask);
};

struct HashData {
    unsigned count;
    unsigned mask;
    HashObject entries[1];
};

struct HashTable {
    HashData* data;
    void FUN_00935940(unsigned capacity);
    void FUN_00937030(const HashPair& pair, unsigned hash);
};

// Inserts a pair into the hash table, relocating an occupied entry when necessary.
// FUNCTION: 0x00937030
void HashTable::FUN_00937030(const HashPair& pair, unsigned hash) {
    if (!data) {
        FUN_00935940(8);
    } else if (data->count * 5 > data->mask * 4 + 4) {
        FUN_00935940(data->mask * 2 + 2);
    }

    HashData* initial = data;
    unsigned index = static_cast<const volatile unsigned&>(hash);
    index &= initial->mask;
    ++initial->count;

    HashData* d = data;
    HashObject* entry = &d->entries[index];
    if (entry->next == -2) {
        GASAsFunctionObject* key = pair.key;
        unsigned value = pair.value;
        entry->next = -1;
        _ReadWriteBarrier();
        entry->key = key;
        entry->value = value;
        return;
    }

    unsigned freeIndex = index;
    do {
        freeIndex = (freeIndex + 1) & d->mask;
    } while (d->entries[freeIndex].next != -2);
    HashObject* freeEntry = &d->entries[freeIndex];
    const unsigned mask = d->mask;
    const unsigned char* bytes = reinterpret_cast<const unsigned char*>(&entry->key);
    unsigned count = sizeof(entry->key);
    unsigned result = 0x1505;
    do {
        unsigned byte = bytes[count - 1];
        result *= 0x1003f;
        --count;
        result += byte;
    } while (count > 0);
    if ((result & mask) == index) {
        if (freeEntry) {
            freeEntry->next = entry->next;
            GASAsFunctionObject* key = static_cast<GASAsFunctionObject* const volatile&>(entry->key);
            freeEntry->key = key;
            freeEntry->value = entry->value;
        }
        entry->key = pair.key;
        entry->value = pair.value;
        _ReadWriteBarrier();
        entry->next = freeIndex;
    } else {
        unsigned prevIndex = entry->FUN_00961670(mask);
        HashObject* prev = &d->entries[prevIndex];
        while (prev->next != index)
            prev = &d->entries[prev->next];
        new (freeEntry) HashObject(*entry);
        prev->next = freeIndex;
        entry->key = pair.key;
        entry->value = pair.value;
        static_cast<volatile int&>(entry->next) = -1;
    }
}
