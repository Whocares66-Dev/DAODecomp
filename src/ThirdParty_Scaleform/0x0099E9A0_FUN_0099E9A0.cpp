struct Entry {
    int next;
    int unk4[2];
};

struct Table {
    unsigned entryCount;
    unsigned sizeMask;
    Entry entries[1];
};

struct Hash {
    Table* table;
};

struct Iterator {
    Hash* hash;
    unsigned index;
    void FUN_0099E9A0();
};

// Advances a hash iterator to the next non-empty entry or one past the table.
// FUNCTION: 0x0099E9A0
void Iterator::FUN_0099E9A0() {
    if (index <= hash->table->sizeMask) {
        ++index;
        while (index <= hash->table->sizeMask) {
            if (hash->table->entries[index].next != -2)
                break;
            ++index;
        }
    }
}
