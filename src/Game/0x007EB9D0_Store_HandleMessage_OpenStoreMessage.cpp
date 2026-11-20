// Candidate for 0x007EB9D0 Store::HandleMessage_OpenStoreMessage.

namespace std {
class wstring {
public:
    wstring(const wchar_t* s);
    ~wstring();
    int unk0;
    union {
        wchar_t* ptr;
        wchar_t buf[8];
    };
    unsigned size;
    unsigned capacity;
    const wchar_t* c_str() const { return capacity >= 8 ? ptr : buf; }
};
}

namespace SmartData {
class TokenObj {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5(std::wstring* name, unsigned hash);
};

class TokenManager {
public:
    static TokenManager* Get();
    void SetObject(unsigned hash, void* obj);
    int unk0;
    TokenObj obj;
};
}

unsigned int Crc32Wide(const wchar_t* data, int length);

namespace Messages {
bool Send(void* param_1, void* param_2);
}

class SetFullScreenGUIMessage {
public:
    SetFullScreenGUIMessage(const std::wstring& n);
    ~SetFullScreenGUIMessage();
    operator void*() const { return (void*)this; }
    int pad[8];
};

class Stub {
public:
    void DestroyMessage_WString_0x4();
};

struct CClientExoAppData {
    char pad0[0x158];
    void* guiSystem;
};
class CClientExoApp {
public:
    CClientExoAppData CClientExoApp_data;
    void* GetGuiSystem() { return CClientExoApp_data.guiSystem; }
};
extern CClientExoApp* g_clientExoApp;

class Store {
public:
    bool HandleMessage_OpenStoreMessage(void* msg);
};

// FUNCTION: 0x007EB9D0
bool Store::HandleMessage_OpenStoreMessage(void* msg)
{
    void* pvVar2 = this ? (void*)((char*)this + 0x18) : 0;
    bool result = true;
    {
        std::wstring name(L"Store");
        SmartData::TokenManager* tm = SmartData::TokenManager::Get();
        unsigned hash = Crc32Wide(name.c_str(), name.size);
        tm->SetObject(hash, pvVar2);
        tm->obj.vf5(&name, hash);
    }
    std::wstring name2(L"Store");
    Messages::Send(SetFullScreenGUIMessage(name2), g_clientExoApp->GetGuiSystem());
    return result;
}
