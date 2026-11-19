namespace std {
class wstring {
public:
    wchar_t buf[8];
    int len, res, ptr;
    wstring(const wstring& source);
    wstring(const wchar_t* s);
    ~wstring();
    void append(const wchar_t* ptr);
};
}

namespace ECBase {
class ECString {
public:
    bool RemoveInvalidCharacters(bool lowercase, bool addAtDot, bool addPunctuation);
    void Assign(const wchar_t* s);
};
}

extern int DAT_00AF0468;

class Resources {
public:
    int unk0;
    void Release();
    ~Resources();
    Resources& operator=(const Resources& other);
    static Resources FindNoWait(const std::wstring& name, unsigned int mode);
};

class CCModule {
public:
    char pad0[0x46c];
    Resources res;
    void PreloadCifResources(const std::wstring& name);
    void OpenCampaignCif(const std::wstring& name);
};

// FUNCTION: 0x00603090
void CCModule::OpenCampaignCif(const std::wstring& name)
{
    std::wstring local2c(name);
    ((ECBase::ECString*)&local2c)->RemoveInvalidCharacters(true, false, false);
    local2c.append(L".cif");
    res = Resources::FindNoWait(local2c, DAT_00AF0468);
    if (res.unk0 == 0) {
        ((ECBase::ECString*)&local2c)->Assign(L"campaign.cif");
        res.Release();
        res = Resources::FindNoWait(local2c, DAT_00AF0468);
    }
    PreloadCifResources(name);
}
