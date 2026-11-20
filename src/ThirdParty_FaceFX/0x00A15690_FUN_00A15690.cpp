struct FUN_00A15690Owner {
    char pad0[0x14];
    int* entries;
    char pad18[4];
    unsigned count;
    int Find(int key);
};

// Returns the index of a nonzero key in the 16-byte entries, or -1.
// FUNCTION: 0x00A15690
int FUN_00A15690Owner::Find(int key) {
    if (key != 0) {
        for (unsigned i = 0; i < count; ++i) {
            if (entries[i * 4] == key)
                return i;
        }
    }
    return -1;
}
