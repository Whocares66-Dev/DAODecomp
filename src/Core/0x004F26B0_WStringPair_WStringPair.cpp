// Candidate for 0x004F26B0 WStringPair::WStringPair.

namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    int pad[7];
};
}

class WStringPair {
public:
    WStringPair();
    int unk0;
    std::wstring first;
    std::wstring second;
};

// FUNCTION: 0x004F26B0
WStringPair::WStringPair()
{
}
