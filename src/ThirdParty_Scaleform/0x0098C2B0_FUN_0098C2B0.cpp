struct GFxTextAllocator;
GFxTextAllocator* __fastcall FUN_00989E90(void* object);
struct T984FA0 { void Clear(int); };
struct TContainer { void Clear(int); };
struct FUN_0098C2B0_Class {
    int pad0[5];
    T984FA0** entries;
    unsigned count;
    int pad1[3];
    unsigned char flags;
    void Process();
};
// Forwards each stored object through Clear, then clears the collection.
// FUNCTION: 0x0098C2B0
void FUN_0098C2B0_Class::Process() {
    unsigned n = count;
    unsigned i = 0;
    if (n > 0) {
        do {
            T984FA0* item = entries[i];
            item->Clear((int)FUN_00989E90(this));
            ++i;
        } while (i < n);
    }
    ((TContainer*)&entries)->Clear(0);
    flags &= 0xfe;
}

