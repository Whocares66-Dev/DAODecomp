// Candidate for 0x007532D0 CCItem::GetRuneSlotMask. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace SmartData {
class Attribute {
public:
    unsigned int Get();
};
}

class CCItem {
public:
    int pad0[0x4d8 / 4];
    SmartData::Attribute runeSlotMask;
    unsigned int GetRuneSlotMask();
};

// FUNCTION: 0x007532D0
unsigned int CCItem::GetRuneSlotMask()
{
    return runeSlotMask.Get();
}
