namespace std {
class wstring {
public:
    wstring();
    wstring(const wstring& other);
    ~wstring();
};
}

class EclipseGame {
public:
    std::wstring GetStartupScript();
private:
    char pad0[0x128];
    std::wstring startupScript;
};

// FUNCTION: 0x006C5370
std::wstring EclipseGame::GetStartupScript()
{
    return startupScript;
}
