namespace std {
    class wstring {
    public:
        int pad[7];
        wstring& operator=(const wchar_t* s);
    };
}

namespace ECBase {
    class ECString {
    public:
        int pad[7];
        void Assign(const wchar_t* s);
    };
}

// keeps its own CNetLayer: C2039 'Assign' : is not a member of 'std::wstring'
class CNetLayer {
public:
    int StartSession(void* name, unsigned int maxPlayers);
private:
    char pad0[0x43114];
    int sessionOpen;
    std::wstring sessionName;
    ECBase::ECString playerPassword;
    ECBase::ECString gameMasterPassword;
    unsigned int maxPlayers;
};

// FUNCTION: 0x00A33910
int CNetLayer::StartSession(void* name, unsigned int maxPlayers)
{
    if (sessionOpen == 1)
        return 0;
    sessionOpen = 1;
    sessionName = (const wchar_t*)name;
    playerPassword.Assign(L"");
    gameMasterPassword.Assign(L"");
    this->maxPlayers = maxPlayers;
    if (maxPlayers > 4)
        this->maxPlayers = 4;
    return 1;
}
