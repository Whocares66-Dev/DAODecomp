// Candidate for 0x0069F5C0 SoundPlayParams::SoundPlayParams. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace std {
struct wstring {
    wstring();
    ~wstring();
};
}

class SoundPlayParams {
public:
    SoundPlayParams();
    int unk0;
    int pad4[4];
    std::wstring text;   // +0x14
};

// FUNCTION: 0x0069F5C0
SoundPlayParams::SoundPlayParams()
{
    unk0 = 0;
}
