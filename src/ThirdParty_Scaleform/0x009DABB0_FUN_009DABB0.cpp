struct EntryValue { char pad[0x18]; int key; };
struct Entry { int unk0; EntryValue* value; };
struct Container {
    Entry* entries;
    int count;
    int FUN_009DABB0(int key);
};
// Finds the first entry whose key is at least the requested key.
// FUNCTION: 0x009DABB0
int Container::FUN_009DABB0(int key) {
    int count = this->count;
    if (!count) return 0;
    int step = count >> 1;
    Entry* entries = this->entries;
    int index = step;
    for (;;) {
        step >>= 1;
        if (step < 1) step = 1;
        int value = entries[index].value->key;
        if (key > value) {
            if (index == count - 1) return count;
            index += step;
        } else if (key < value) {
            if (index == 0 || key > entries[index-1].value->key) return index;
            index -= step;
        } else {
            while (index && entries[index-1].value->key >= key) --index;
            return index;
        }
    }
}

