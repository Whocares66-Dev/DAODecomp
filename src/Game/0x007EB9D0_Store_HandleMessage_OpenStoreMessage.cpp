// Candidate for 0x007EB9D0 Store::HandleMessage_OpenStoreMessage.
#include "SetFullScreenGUIMessage.h"

__forceinline void* operator new(unsigned int, void* p) { return p; }

// Union storage retains the original objects' stack-protection classification.
class StoreString {
    union { char storage[sizeof(std::wstring)]; void* alignment; };
public:
    __forceinline StoreString(const wchar_t* s) { new (storage) std::wstring(s); }
    __declspec(noinline) ~StoreString() { get().~wstring(); }
    std::wstring& get() { return *reinterpret_cast<std::wstring*>(storage); }
    const wchar_t* c_str() const {
        return *reinterpret_cast<const unsigned*>(storage + 24) >= 8
            ? *reinterpret_cast<const wchar_t* const*>(storage + 4)
            : reinterpret_cast<const wchar_t*>(storage + 4);
    }
    unsigned length() const { return *reinterpret_cast<const unsigned*>(storage + 20); }
};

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
bool Send(const SetFullScreenGUIMessage&, void* param_2);
}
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
        StoreString name(L"Store");
        SmartData::TokenManager* tm = SmartData::TokenManager::Get();
        unsigned hash = Crc32Wide(name.c_str(), name.length());
        tm->SetObject(hash, pvVar2);
        tm->obj.vf5(&name.get(), hash);
    }
    StoreString name2(L"Store");
    Messages::Send(SetFullScreenGUIMessage(name2.get()), g_clientExoApp->GetGuiSystem());
    return result;
}
