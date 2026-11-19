// Candidate for 0x007F4DC0 SlotItemLocation::SameKey. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class SlotItemLocation {
public:
    bool SameKey(const SlotItemLocation& a, const SlotItemLocation& b) const;
private:
    int pad0[2];
    int unk8;
};

// FUNCTION: 0x007F4DC0
bool SlotItemLocation::SameKey(const SlotItemLocation& a, const SlotItemLocation& b) const
{
    return a.unk8 == b.unk8;
}
