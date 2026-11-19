namespace std {
class wstring {
public:
    void* ptr;
    wstring& operator=(const wstring& other);
    ~wstring();
};
}

class CCModule {
public:
    char pad0[0x350];
    std::wstring sharedCharAreaName;
    void SetSharedCharAreaName(std::wstring w0, int w1, int w2, int w3, int w4, int w5, int w6);
};

// FUNCTION: 0x00652370
void CCModule::SetSharedCharAreaName(std::wstring w0, int w1, int w2, int w3, int w4, int w5, int w6)
{
    sharedCharAreaName = w0;
}
