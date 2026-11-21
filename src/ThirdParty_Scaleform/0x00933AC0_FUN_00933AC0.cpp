struct Entry {
    int next;
    int unk4[5];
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
    void FUN_00933AC0();
};

// Advances a hash iterator to the next non-empty entry or one past the table.
// FUNCTION: 0x00933AC0
void Iterator::FUN_00933AC0() {
    if (index <= hash->table->sizeMask) {
        ++index;
        while (index <= hash->table->sizeMask) {
            if (hash->table->entries[index].next != -2)
                break;
            ++index;
        }
    }
}
