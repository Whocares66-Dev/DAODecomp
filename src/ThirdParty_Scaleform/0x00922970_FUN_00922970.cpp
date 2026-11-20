struct T {
    int pad0[5];
    int* first;
    unsigned count;
    int* FUN_009228F0(void* key);
    int* FUN_00922930(void* key);
    int* FUN_00922970(void* key, unsigned char* flags, int type);
};

// Searches the table for an entry matching the key and flags.
// FUNCTION: 0x00922970
int* T::FUN_00922970(void* key, unsigned char* flags, int type) {
    int* p = FUN_009228F0(key);
    while (p) {
        if (p[3] == type && ((*flags & p[2]) == p[2]))
            return p;
        p = FUN_00922930(p);
    }
    return 0;
}
