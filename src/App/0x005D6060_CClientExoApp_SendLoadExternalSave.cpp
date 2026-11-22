// Candidate for 0x005D6060 CClientExoApp::SendLoadExternalSave. Check: python tools/daocheck.py <this file>

#include "LoadExternalSaveMessage.h"  // verified class header (tools/adopt.py)
// The verified header exposes string lifetime operations; assignment uses
// the standard basic_string member at the same string storage.
namespace std {
template<class Char> class basic_string {
public:
    basic_string& operator=(const Char* s);
};
}

namespace Messages {
bool Send(void* param_1, void* param_2);
}

inline void* operator new(unsigned int, void* storage) { return storage; }

// Keep the original stack buffer and its /GS protection while using the
// verified message declaration for construction, access, and destruction.
struct LoadExternalSaveStorage {
    char storage[sizeof(LoadExternalSaveMessage)];
    __forceinline LoadExternalSaveStorage() { new (storage) LoadExternalSaveMessage; }
    __forceinline ~LoadExternalSaveStorage() { get()->LoadExternalSaveMessage::~LoadExternalSaveMessage(); }
    __forceinline LoadExternalSaveMessage* get() { return reinterpret_cast<LoadExternalSaveMessage*>(storage); }
};

class SaveLoadProxy;

class CClientExoApp {
public:
    char pad0[0x150];
    SaveLoadProxy* saveLoadProxy;
    char pad1[0x204 - 0x154];
    int unk204;

    static void __stdcall SendLoadExternalSave(void* path);
};

extern CClientExoApp* g_clientExoApp;

// FUNCTION: 0x005D6060
void __stdcall CClientExoApp::SendLoadExternalSave(void* path)
{
    CClientExoApp* app = g_clientExoApp;
    void* p = path;
    app->unk204 = 1;
    LoadExternalSaveStorage msg;
    reinterpret_cast<std::basic_string<wchar_t>&>(msg.get()->name) = (const wchar_t*)p;
    void* proxy = g_clientExoApp->saveLoadProxy;
    Messages::Send(msg.get(), proxy);
}
