// Candidate for 0x00A33EC0 CNetLayer::SetSessionName. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace std {
class wstring {
public:
    wstring& operator=(const wstring& other);
};
}

class CNetLayer {
public:
    std::wstring& SetSessionName(const std::wstring& name);
private:
    int pad0[0x43118 / 4];
    std::wstring sessionName;
};

// FUNCTION: 0x00A33EC0
std::wstring& CNetLayer::SetSessionName(const std::wstring& name)
{
    return sessionName = name;
}
