namespace std {
class wstring {
public:
    wstring(const wstring& source);
    ~wstring();
    int a, b, c, d;
};
}

class EclipseGame {
public:
    char pad0[0x234];
    std::wstring locale;
    std::wstring GetLocaleOverride();
};

// FUNCTION: 0x005DD800
std::wstring EclipseGame::GetLocaleOverride()
{
    return locale;
}
