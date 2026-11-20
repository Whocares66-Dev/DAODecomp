// Candidate for 0x00433E60 FUN_00433E60. Check: python tools/daocheck.py <this file>

struct FeslArrayOwner {
    int** items;           // first member: array of pointers
};

struct FeslLookup {
    int unk0;
    FeslArrayOwner* owner; // at +4
    int Get(int index);
};

// FUNCTION: 0x00433E60
int FeslLookup::Get(int index)
{
    return *owner->items[index];
}
