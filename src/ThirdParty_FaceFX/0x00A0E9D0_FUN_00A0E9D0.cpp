struct EntryList {
    void* entries;
    int pad;
    unsigned count;
    int FUN_00A0E9D0(int key);
};

bool FUN_00A08D30(void* entry, int key);

// Returns the index of the first matching entry, or -1.
// FUNCTION: 0x00A0E9D0
int EntryList::FUN_00A0E9D0(int key) {
    unsigned count = this->count;
    unsigned index = 0;
    if (count > 0) {
        int offset = 0;
        do {
            void* entry = (char*)this->entries + offset;
            if (FUN_00A08D30(entry, key))
                return index;
            ++index;
            offset += 0x10;
        } while (index < count);
    }
    return -1;
}

