extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

struct HashObject {
    unsigned next;
    unsigned key;
    float value;

    unsigned FUN_00961670(unsigned mask);

    __forceinline HashObject& operator=(const HashObject& rhs) {
        next = rhs.next;
        key = rhs.key;
        value = rhs.value;
        return *this;
    }
};

struct HashTableData {
    unsigned count;
    unsigned mask;
    HashObject entries[1];
};

struct HashTable {
    struct KeyValueRefs {
        const unsigned* key;
        const float* value;
    };

    HashTableData* data;
    void FUN_009616A0(unsigned capacity);
    void FUN_00962380(const KeyValueRefs* pair, unsigned hash);
};

// Inserts a key and value into the hash table, relocating an occupied slot if needed.
// FUNCTION: 0x00962380
void HashTable::FUN_00962380(const KeyValueRefs* pair, volatile unsigned hash) {
    if (!data) {
        FUN_009616A0(8);
    } else if (data->count * 5 > data->mask * 4 + 4) {
        FUN_009616A0(data->mask * 2 + 2);
    }

    HashTableData* current = data;
    unsigned index = hash;
    index &= current->mask;
    ++current->count;
    HashTableData* table = data;
    HashObject* entry = &table->entries[index];
    if (entry->next == 0xfffffffe) {
        const unsigned* keyPtr = pair->key;
        float value = *pair->value;
        unsigned key = *keyPtr;
        volatile struct { unsigned key; float value; } temp;
        temp.value = value;
        static_cast<volatile HashObject*>(entry)->next = 0xffffffff;
        entry->value = temp.value;
        entry->key = key;
        return;
    }

    unsigned mask = table->mask;
    unsigned freeIndex = index;
    do {
        freeIndex = (freeIndex + 1) & mask;
    } while (table->entries[freeIndex].next != 0xfffffffe);
    HashObject* freeEntry = &table->entries[freeIndex];

    unsigned count = sizeof(entry->key);
    unsigned h = 0x1505;
    do {
        h *= 0x1003f;
        --count;
        h += *(reinterpret_cast<const unsigned char*>(entry) + count + 4);
    } while (count > 0);

    if ((h & mask) == index) {
        if (freeEntry) {
            *freeEntry = *entry;
        }
        entry->key = *pair->key;
        entry->value = *pair->value;
        _ReadWriteBarrier();
        entry->next = freeIndex;
        return;
    }

    unsigned home = entry->FUN_00961670(mask);
    HashObject* prev = &table->entries[home];
    while (prev->next != index) {
        prev = &table->entries[prev->next];
    }
    if (freeEntry) {
        *freeEntry = *entry;
    }
    prev->next = freeIndex;
    entry->key = *pair->key;
    entry->value = *pair->value;
    static_cast<volatile HashObject*>(entry)->next = 0xffffffff;
}
