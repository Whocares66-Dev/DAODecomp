// Candidate for 0x004D1F60 LocString::operator!=. Check: python tools/daocheck.py <this file>

class LocString {
public:
    bool operator==(const LocString& other) const;
    bool operator!=(const LocString& other) const;
    char pad0[0x28];
};

// FUNCTION: 0x004D1F60
bool LocString::operator!=(const LocString& other) const
{
    return !(*this == other);
}
