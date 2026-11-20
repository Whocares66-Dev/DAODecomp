struct LookupData {
    char pad0[0x18];
    int* entries;
    unsigned count;
    int FUN_0094E080(int key);
};

// Scans 8-byte key/value entries and returns the value for a matching key.
// FUNCTION: 0x0094E080
int LookupData::FUN_0094E080(int key) {
    for (unsigned i = 0; i < count; ++i) {
        if (entries[i * 2] == key)
            return entries[i * 2 + 1];
    }
    return 0;
}
