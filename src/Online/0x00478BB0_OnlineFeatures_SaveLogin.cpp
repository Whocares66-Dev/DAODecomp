namespace std {
class wstring {
public:
    wstring(const wchar_t* s);
    ~wstring();
private:
    int pad[7];
};
}

class ByteFlag {
public:
    unsigned char GetByte_0xC();
};

class LoginStore {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54(void* arg);
};

class CClientOptions {
public:
    void SaveToDragonAgeIni();
    char pad0[0x208];
    LoginStore loginStore;
    char pad1[0x230 - 0x208 - sizeof(LoginStore)];
    ByteFlag flag230;
    char pad2[0x240 - 0x231];
    ByteFlag flag240;
};

extern CClientOptions* g_ClientOptions;

class OnlineFeatures {
public:
    void SaveLogin();
private:
    char pad0[0x6BE8];
    int unk6BE8;
};

// FUNCTION: 0x00478BB0
void OnlineFeatures::SaveLogin()
{
    CClientOptions* opts = g_ClientOptions;
    if (opts != 0) {
        if (opts->flag230.GetByte_0xC() == 0 && opts->flag240.GetByte_0xC() == 0) {
            std::wstring s(L"");
            opts->loginStore.vf54(&s);
        }
        else {
            opts->loginStore.vf54(&unk6BE8);
        }
        opts->SaveToDragonAgeIni();
    }
}
