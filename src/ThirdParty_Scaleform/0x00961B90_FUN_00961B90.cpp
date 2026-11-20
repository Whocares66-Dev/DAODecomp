struct HashEntry {
    unsigned next;
    unsigned value;
    unsigned unk8;
    unsigned unkC;

    __forceinline unsigned Hash() const
    {
        unsigned count = sizeof(value);
        unsigned hash = 0x1505;
        const unsigned char* bytes = reinterpret_cast<const unsigned char*>(&value);
        do {
            hash = hash * 0x1003f + bytes[--count];
        } while (count > 0);
        return hash;
    }
};

struct HashTableData {
    unsigned unk0;
    unsigned mask;
    HashEntry entries[1];
};

struct HashTable {
    HashTableData* data;
    unsigned FUN_00961B90(const unsigned* const* key, unsigned index) const;
};

// Searches a bucket chain and returns the matching entry's index or -1.
// FUNCTION: 0x00961B90
unsigned HashTable::FUN_00961B90(const unsigned* const* key, unsigned index) const
{
    const HashTableData* table = data;
    unsigned result = index;
    const HashEntry* entry = &table->entries[index];
    const unsigned mask = table->mask;
    if (entry->next != -2) {
        unsigned hash = entry->Hash();
        if ((hash & mask) == index) {
            for (;;) {
                hash = entry->Hash();
                if ((hash & mask) == index && entry->value == **key)
                    return result;
                result = entry->next;
                if (result == -1)
                    break;
                entry = &table->entries[result];
            }
        }
    }
    return -1;
}
