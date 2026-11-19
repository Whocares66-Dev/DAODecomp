// Candidate for 0x00497560 AddInItem::HasFlag. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class AddInItem {
public:
    int pad0[0x134 / 4];
    unsigned int flags134;
    bool HasFlag(unsigned int mask) const;
};

// FUNCTION: 0x00497560
bool AddInItem::HasFlag(unsigned int mask) const
{
    if (flags134 & mask)
        return true;
    return false;
}
