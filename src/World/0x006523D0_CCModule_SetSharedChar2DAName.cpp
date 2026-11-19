namespace std {
class wstring {
public:
    int pad0[7];
    ~wstring();
    wstring& operator=(const wstring& other);
};
}

class CCModule {
public:
    char pad0[0x36C];
    std::wstring sharedChar2DAName;
    void SetSharedChar2DAName(std::wstring name);
};

// FUNCTION: 0x006523D0
void CCModule::SetSharedChar2DAName(std::wstring name)
{
    sharedChar2DAName = name;
}
