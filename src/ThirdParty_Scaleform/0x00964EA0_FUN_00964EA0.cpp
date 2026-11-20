struct Entry {
    char pad0[0x10];
    int value10;
    int value14;
    unsigned char pad18;
};
struct Wrapper {
    char pad0[0x1ac];
    Entry* entry;
    void Update(int value14, unsigned value10);
};
// Forwards two values into the wrapped entry when it exists.
// FUNCTION: 0x00964EA0
void Wrapper::Update(int value14, unsigned value10) {
    if (entry) {
        entry->value14 = value14;
        entry->value10 = entry->pad18 ? 0 : value10;
    }
}
