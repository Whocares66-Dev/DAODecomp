// Candidate for 0x007CA5C0 ListItemLocation::SameKey. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class ListItemLocation {
public:
    bool SameKey(const int& a, const int& b) const;
};

// FUNCTION: 0x007CA5C0
bool ListItemLocation::SameKey(const int& a, const int& b) const
{
    return a == b;
}
