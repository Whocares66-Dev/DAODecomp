// Candidate for 0x005D6060 CClientExoApp::SendLoadExternalSave. Check: python tools/daocheck.py <this file>

namespace std {
struct wstring {
    char pad[0x1c];
    wstring& operator=(const wchar_t* s);
    ~wstring();
};
}

namespace Messages {
bool Send(void* param_1, void* param_2);
}

class LoadExternalSaveMessage {
public:
    int vptr;
    std::wstring path;
    LoadExternalSaveMessage();
    ~LoadExternalSaveMessage();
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
    LoadExternalSaveMessage msg;
    msg.path = (const wchar_t*)p;
    void* proxy = g_clientExoApp->saveLoadProxy;
    Messages::Send(&msg, proxy);
}
