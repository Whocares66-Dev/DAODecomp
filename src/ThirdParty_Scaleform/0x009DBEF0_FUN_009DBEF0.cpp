struct Entry { int pad[5]; int key; int pad2[4]; };
struct FUN_009DBEF0_t {
    Entry* entries;
    unsigned count;
    void* Find(int key);
};
// FUNCTION: 0x009DBEF0
void* FUN_009DBEF0_t::Find(int key) {
    unsigned i = 0;
    while (i < count) {
        if (entries[i].key == key)
            return &entries[i];
        ++i;
    }
    return 0;
}
