struct Fesl {
    int pad0[2];
    struct Entry { int key; int value; } entries[8];
    void FUN_00423550(int key, int value);
};

// Adds a key/value pair to the first empty entry in the inline table.
// FUNCTION: 0x00423550
void Fesl::FUN_00423550(int key, int value) {
    for (Entry* p = entries; p < entries + 8; ++p) {
        if (p->key == 0) {
            p->key = key;
            p->value = value;
            return;
        }
    }
}
