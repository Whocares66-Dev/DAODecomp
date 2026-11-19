// Candidate for 0x00402A10 std::wstring::~wstring. Check: python tools/daocheck.py <this file>
// A standard-library function: see AGENTS.md, "Standard-library functions". Include the real
// header, declare the element type, instantiate, and keep the name after the address below.

namespace std {
class wstring {
public:
    int pad[7];
    ~wstring();
};
}

struct Holder {
    int a, b, c;
    std::wstring s;
    ~Holder();
};

// FUNCTION: 0x00402A10 Holder::~Holder
Holder::~Holder() {}
