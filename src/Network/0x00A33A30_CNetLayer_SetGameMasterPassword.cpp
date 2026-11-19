// Candidate for 0x00A33A30 CNetLayer::SetGameMasterPassword.

namespace std {
class wstring {
public:
    wstring& operator=(const wchar_t* s);
};
}

class CNetLayer {
public:
    int SetGameMasterPassword(const wchar_t* password);
private:
    int pad0[0x43114 / 4];
    int sessionOpen;
    int pad1[(0x43150 - 0x43118) / 4];
    std::wstring gameMasterPassword;
};

// FUNCTION: 0x00A33A30
int CNetLayer::SetGameMasterPassword(const wchar_t* password)
{
    if (sessionOpen == 0)
        return 0;
    gameMasterPassword = password;
    return 1;
}
