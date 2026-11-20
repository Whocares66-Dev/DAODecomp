// Candidate for 0x0090B3D0 FUN_0090B3D0. Check: python tools/daocheck.py <this file>

struct GMemory {
    static void __stdcall Free(void* ptr);
};

struct TableEntry {
    int key;
    int value;
};

struct Table {
    int unk0;
    unsigned count;
    TableEntry entries[1];
};

// Marks every entry of the table at *self empty (key -2), frees the table and clears *self.
// FUNCTION: 0x0090B3D0
void __fastcall FUN_0090B3D0(Table** self)
{
    if (*self != 0) {
        unsigned i = 0;
        unsigned n = (*self)->count;
        do {
            if ((*self)->entries[i].key != -2)
                (*self)->entries[i].key = -2;
            i = i + 1;
        } while (i <= n);
        GMemory::Free(*self);
        *self = 0;
    }
}
