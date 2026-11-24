// Candidate for 0x005D6060 CClientExoApp::SendLoadExternalSave. Check: python tools/daocheck.py <this file>

#include "LoadExternalSaveMessage.h"  // verified class header (tools/adopt.py)

namespace Messages {
bool Send(void* param_1, void* param_2);
}

class SaveLoadProxy;

class CClientExoApp {
public:
    char pad0[0x150];
    SaveLoadProxy* saveLoadProxy;
    char pad1[0x204 - 0x154];
    int unk204;

    static void __stdcall SendLoadExternalSave(const ECBase::ECString& path);
};

extern CClientExoApp* g_clientExoApp;

// FUNCTION: 0x005D6060
void __stdcall CClientExoApp::SendLoadExternalSave(const ECBase::ECString& path)
{
    CClientExoApp* app = g_clientExoApp;

    app->unk204 = 1;
    LoadExternalSaveMessage msg;
    msg.name = path;
    void* proxy = g_clientExoApp->saveLoadProxy;
    Messages::Send(&msg, proxy);
}
