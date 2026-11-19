namespace std {
class wstring {
public:
    wstring(const wstring& other);
    ~wstring();
private:
    int pad[3];
    wchar_t buf[8];
};
}

class Stub {
public:
    void* GetAddress_0xC();
};

class CClientOptions {
public:
    char pad0[0x208];
};

extern CClientOptions* g_ClientOptions;

class OnlineFeatures {
public:
    void LoadSavedLogin();
    void SetCurrentAccountName(const std::wstring& name);
};

// FUNCTION: 0x00478C70
void OnlineFeatures::LoadSavedLogin()
{
    if (g_ClientOptions != 0) {
        Stub* s = (Stub*)((char*)g_ClientOptions + 0x208);
        std::wstring name(*(const std::wstring*)s->GetAddress_0xC());
        SetCurrentAccountName(name);
    }
}
