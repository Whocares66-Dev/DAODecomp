namespace std {
class wstring {
public:
    int unk0;
    union { wchar_t* ptr; wchar_t buf[8]; };
    unsigned int size;
    unsigned int cap;
    wstring() {}
    wstring(const wchar_t* s);
    wstring(const char* s);
    ~wstring();
};
}

namespace ECBase {
class ECString : public std::wstring {
public:
    bool operator!=(ECString* other);
};
}

class EclipseGame {
public:
    static EclipseGame* Get();
    ECBase::ECString GetVOLanguageOverride();
    ECBase::ECString GetLocaleOverride();
};

unsigned int Crc32Wide(void* data, int length);
void* operator new(unsigned int size);

namespace SmartData {
class TokenInner {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void Register(std::wstring* name, unsigned int hash);
};
class TokenManager {
public:
    int unk0;
    TokenInner inner4;
    static TokenManager* Get();
    void SetObject(unsigned int hash, void* obj);
};
}

class OptionBlock {
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void SetOverride(void* s);
};

class CClientOptions {
public:
    char pad0[0x118];
    OptionBlock block118;
    char pad1[0x140 - 0x118 - sizeof(OptionBlock)];
    OptionBlock block140;
    char pad2[0x57c - 0x140 - sizeof(OptionBlock)];
    char pad3[0x940 - 0x57c];
    CClientOptions();
    static void CreateGlobals(void);
    void LoadFromDragonAgeIni();
    void CopyToSaved(bool keep);
};

extern CClientOptions* g_ClientOptions;
extern CClientOptions* g_ClientOptionsSaved;
extern CClientOptions* g_ClientOptionsDefaults;

// FUNCTION: 0x005EC7A0
void __cdecl CClientOptions::CreateGlobals(void)
{
    g_ClientOptions = new CClientOptions();
    {
        std::wstring name(L"ClientOptions");
        CClientOptions* obj = g_ClientOptions;
        SmartData::TokenManager* tm = SmartData::TokenManager::Get();
        unsigned int h = Crc32Wide(name.cap >= 8 ? name.ptr : name.buf, name.size);
        tm->SetObject(h, obj);
        tm->inner4.Register(&name, h);
    }
    {
        std::wstring name(L"DebugOptions");
        void* sub = (char*)g_ClientOptions + 0x57c;
        SmartData::TokenManager* tm = SmartData::TokenManager::Get();
        unsigned int h = Crc32Wide(name.cap >= 8 ? name.ptr : name.buf, name.size);
        tm->SetObject(h, sub);
        tm->inner4.Register(&name, h);
    }
    g_ClientOptionsSaved = new CClientOptions();
    g_ClientOptionsDefaults = new CClientOptions();
    g_ClientOptions->LoadFromDragonAgeIni();
    bool b;
    {
        std::wstring s("");
        b = EclipseGame::Get()->GetVOLanguageOverride().operator!=((ECBase::ECString*)&s);
    }
    if (b) {
        g_ClientOptions->block140.SetOverride(&EclipseGame::Get()->GetVOLanguageOverride());
    }
    {
        std::wstring s("");
        b = EclipseGame::Get()->GetLocaleOverride().operator!=((ECBase::ECString*)&s);
    }
    if (b) {
        g_ClientOptions->block118.SetOverride(&EclipseGame::Get()->GetLocaleOverride());
    }
    g_ClientOptions->CopyToSaved(false);
}
