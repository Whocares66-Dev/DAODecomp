// Candidate for 0x0069F780 StringHandlePair::~StringHandlePair.

namespace std {
template<class C> struct char_traits_stub {};
struct wstring {
    ~wstring();
};
}

class Resources {
public:
    void Release();
};

class StringHandlePair {
public:
    std::wstring text;
    int pad0[6];
    Resources res;
    ~StringHandlePair();
};

// FUNCTION: 0x0069F780
StringHandlePair::~StringHandlePair()
{
    res.Release();
}
