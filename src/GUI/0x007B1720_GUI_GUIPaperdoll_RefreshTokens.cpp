// Candidate for 0x007B1720 GUI::GUIPaperdoll::RefreshTokens. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace SmartData {
struct TokenStringObserver {
    void Refresh();  // 0x005C7CE0
};
}

namespace GUI {
class GUIPaperdoll {
public:
    int pad0[0x8C / 4];
    SmartData::TokenStringObserver tokenObserver;
    void RefreshTokens();
};
}

// FUNCTION: 0x007B1720
void GUI::GUIPaperdoll::RefreshTokens()
{
    tokenObserver.Refresh();
}
