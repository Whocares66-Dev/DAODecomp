struct FeslItem { char pad[0x84]; bool flag; char pad2[3]; };
struct FeslItemVec {
    int unk0;
    FeslItem* first;
    FeslItem* last;
    FeslItem* cap;
    __forceinline void CountFlagged(int& n) const
    {
        for (const FeslItem* it = first; it != last; ++it) {
            if (it->flag)
                ++n;
        }
    }
};
struct FeslGroup { char pad[0x4c]; FeslItemVec items; char pad2[0x64 - 0x5c]; };
struct FeslOwner {
    char pad[0xe0];
    FeslGroup* groupsBegin;
    FeslGroup* groupsEnd;
    int FUN_00437DC0();
};

// Counts flagged items across all groups; returns the byte size needed (0x80 + 0x60 each) or 0.
// FUNCTION: 0x00437DC0
int FeslOwner::FUN_00437DC0()
{
    int count = 0;
    for (FeslGroup* g = groupsBegin; g != groupsEnd; ++g)
        g->items.CountFlagged(count);
    int size = count * 0x60;
    if (size != 0)
        return size + 0x80;
    return 0;
}
