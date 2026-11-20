// Candidate for 0x00423580 FUN_00423580. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class Entry8048 {
public:
    int unk0;
    int unk4;
};

class FeslContainer {
public:
    int pad0[2];
    Entry8048 entries[8];
    void Remove(int value);
};

// FUNCTION: 0x00423580
void FeslContainer::Remove(int value)
{
    Entry8048* entry = entries;
    Entry8048* end = entries + 8;
    if (!(entry < end))
        return;
loop:
    if (entry->unk0 == value)
        goto clear;
    ++entry;
    if (entry < end)
        goto loop;
    return;
clear:
    entry->unk0 = 0;
    entry->unk4 = 0;
}
