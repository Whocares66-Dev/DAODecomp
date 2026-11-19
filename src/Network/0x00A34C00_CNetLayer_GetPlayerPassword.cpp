namespace std {
class wstring {
public:
    int pad[7];
};
}

extern std::wstring g_emptyString;

class CNetLayer {
public:
    void* GetPlayerPassword();
private:
    char pad0[0x43114];
    int sessionOpen;
    char pad1[0x43134 - 0x43118];
    std::wstring playerPassword;
};

// FUNCTION: 0x00A34C00
void* CNetLayer::GetPlayerPassword()
{
    std::wstring* result = &g_emptyString;
    if (sessionOpen != 0)
        result = &playerPassword;
    return result;
}
