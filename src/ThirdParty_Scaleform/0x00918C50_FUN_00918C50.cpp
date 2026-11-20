struct Entry {
    unsigned next;
    unsigned key;
    unsigned unk8;
};

struct Data {
    unsigned unk0;
    unsigned mask;
    Entry entries[1];
};

struct Table {
    Data* data;
    unsigned FUN_00918C50(const unsigned* key, unsigned bucket);
};

__forceinline unsigned Hash(const Entry* entry)
{
    unsigned i = 4;
    unsigned h = 0x1505;
    do {
        h *= 0x1003f;
        --i;
        h += reinterpret_cast<const unsigned char*>(entry)[i + 4];
    } while (i > 0);
    return h;
}

// Finds a key in the indexed hash chain.
// FUNCTION: 0x00918C50
unsigned Table::FUN_00918C50(const unsigned* key, unsigned bucket)
{
    Data* d = data;
    unsigned result = bucket;
    unsigned mask = d->mask;
    Entry* entry = &d->entries[bucket];
    if (entry->next != -2) {
        if ((Hash(entry) & mask) == bucket) {
            do {
                if ((Hash(entry) & mask) == bucket && entry->key == *key)
                    return result;
                result = entry->next;
                if (result == -1)
                    break;
                entry = &d->entries[result];
            } while (true);
        }
    }
    return -1;
}
