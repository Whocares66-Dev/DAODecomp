struct Entry { int a, b, c; };
struct ScaleformEntryList {
    int pad0[0x2d];
    struct Container { int* entries; int FUN_00934B50(int last); } container;
    int count;
    int* FUN_00936190(int* __restrict out);
};

// Copies the current 12-byte entry, then removes it from the entry list.
// FUNCTION: 0x00936190
int* ScaleformEntryList::FUN_00936190(int* __restrict out) {
    int index = count;
    Entry* entry = (Entry*)(container.entries + index * 3 - 3);
    *(Entry*)out = *entry;
    container.FUN_00934B50(index - 1);
    return out;
}

