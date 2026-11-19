namespace std {
class wstring {
public:
    wstring(const wstring& other);
    wstring& operator=(const wstring& other);
    ~wstring();
private:
    int unk[7];
};
}

class EclipseGame {
public:
    char pad0[0x128];
    std::wstring startupScript;
    void SetStartupScript(std::wstring script);
};

// FUNCTION: 0x006C5310
void EclipseGame::SetStartupScript(std::wstring script)
{
    startupScript = script;
}
