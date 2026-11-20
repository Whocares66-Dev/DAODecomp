struct FUN_009DBFD0_Entry {
    int pad0[9];
    unsigned char flags;
    unsigned char pad25[3];
};

struct FUN_009DBFD0_Object {
    FUN_009DBFD0_Entry* items;
    unsigned count;
    int pad8[4];
    unsigned char pad18;
    unsigned char state;

    bool Check();
};

// Scans entries until one has a low flag bit set and caches the result in state.
// FUNCTION: 0x009DBFD0
bool FUN_009DBFD0_Object::Check() {
    if (state == 0) {
        unsigned n = count;
        state = 0xff;
        for (unsigned i = 0; i < n; ++i) {
            if (items[i].flags & 7) {
                state = 1;
                break;
            }
        }
    }
    return state == 1;
}
