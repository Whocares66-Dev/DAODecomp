struct Entry { char pad0[0x70]; int key; char pad74[0x14]; };
struct Container {
    char pad0[0x40];
    Entry* first;
    Entry* last;
    void* FUN_00437BF0(int key);
};
// Searches the entry range for a matching key and returns its object at +0x10.
// FUNCTION: 0x00437BF0
void* Container::FUN_00437BF0(int key) {
    Entry* p = first;
    Entry* end = last;
    while (p != end) {
        void* result = (char*)p + 0x10;
        if (p->key == key) return result;
        ++p;
    }
    return 0;
}
