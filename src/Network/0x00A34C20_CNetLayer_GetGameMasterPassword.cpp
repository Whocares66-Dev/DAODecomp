namespace std {
class wstring {
public:
    int raw[7];
    ~wstring();
};
}

extern std::wstring g_emptyString;

class CNetLayer {
public:
    void* GetGameMasterPassword();
private:
    int pad0[0x43114 / 4];
    int sessionOpen;
    int pad1[(0x43150 - 0x43118) / 4];
    std::wstring gameMasterPassword;
};

// FUNCTION: 0x00A34C20
void* CNetLayer::GetGameMasterPassword()
{
    void* result = &g_emptyString;
    if (sessionOpen != 0)
        result = &gameMasterPassword;
    return result;
}
