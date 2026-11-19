// Candidate for 0x00401C90 LocString::~LocString. Check: python tools/daocheck.py <this file>

namespace std {
    class wstring {
    public:
        ~wstring();
    };
}

class LocString {
public:
    ~LocString();
    char pad0[8];
    std::wstring text;
};

// FUNCTION: 0x00401C90
LocString::~LocString()
{
}
