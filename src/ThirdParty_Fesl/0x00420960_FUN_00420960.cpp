// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR

struct FeslSlotEntry {
    char used;
    char pad[0x2B];
};

class FeslSlotTable {
public:
    int unk00[5];
    int count;
    char pad18[0x2E40 - 0x18];
    FeslSlotEntry entries[0x20];

    FeslSlotEntry* FUN_00420960();
};

// Allocates the first unused entry in the 32-slot table and updates the high-water count.
// FUNCTION: 0x00420960
FeslSlotEntry* FeslSlotTable::FUN_00420960() {
    for (int i = 0; i < 0x20; ++i) {
        if (!entries[i].used) {
            entries[i].used = 1;
            if (i + 1 > count)
                count = i + 1;
            return &entries[i];
        }
    }
    return 0;
}
