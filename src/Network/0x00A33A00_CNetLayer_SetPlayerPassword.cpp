namespace std {
class wstring {
public:
    wstring& operator=(const wchar_t* s);
};
}

class CNetLayer {
public:
    int SetPlayerPassword(const wchar_t* password);
private:
    int pad0[0x43114 / 4];
    int sessionOpen;
    int pad1[(0x43134 - 0x43118) / 4];
    std::wstring playerPassword;
};

// FUNCTION: 0x00A33A00
int CNetLayer::SetPlayerPassword(const wchar_t* password)
{
    if (sessionOpen == 0)
        return 0;
    playerPassword = password;
    return 1;
}
