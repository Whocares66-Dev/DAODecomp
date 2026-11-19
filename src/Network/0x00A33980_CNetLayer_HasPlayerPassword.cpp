#include <windows.h>

namespace std {
class wstring {
public:
    wstring(const char* text);
    ~wstring();
private:
    int pad0[7];
};
}

namespace ECBase {
class ECString {
public:
    bool operator!=(const std::wstring& other);
};
}

// keeps its own CNetLayer: C2039 '!=' : is not a member of 'std::wstring'
class CNetLayer {
public:
    int HasPlayerPassword();
private:
    int pad0[0x43134 / 4];
    ECBase::ECString playerPassword;
};

// FUNCTION: 0x00A33980
int CNetLayer::HasPlayerPassword()
{
    bool r;
    {
        std::wstring s("");
        r = playerPassword.operator!=(s);
    }
    return r != false;
}
