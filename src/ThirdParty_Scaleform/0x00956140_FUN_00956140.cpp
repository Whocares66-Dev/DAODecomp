// Candidate for 0x00956140 FUN_00956140. Check: python tools/daocheck.py <this file>

// A growable array of 4-byte items at +0xa80 (data pointer, then count).
struct PtrArray {
    int* data;
    unsigned count;
    void FUN_0096B5A0(unsigned index);   // removes the item at index (ret 4)
};

// Owner class; the array lives at +0xa80. Class name not known from the packet.
struct Owner {
    char pad0[0xa80];
    PtrArray arr;
    void FUN_00956140(int value);
};

// Removes the first item equal to value from the array (no-op if none).
// FUNCTION: 0x00956140
void Owner::FUN_00956140(int value) {
    unsigned i = 0;
    unsigned n = arr.count;
    if (!(i < n)) return;
    int* p = arr.data;
    do {
        if (*p == value) {
            arr.FUN_0096B5A0(i);
            return;
        }
        ++i;
        ++p;
    } while (i < n);
}
