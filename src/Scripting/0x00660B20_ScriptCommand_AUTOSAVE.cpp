#include <windows.h>
#include "SaveGameMessage.h"  // verified class header (tools/adopt.py)
// Keep the legacy message string declaration separate from the STL string.
#define std NativeStd
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#undef std

class Stub {
public:
    bool GetByte_0xC();
};

namespace Messages {
    bool Send(void* param_1, void* param_2);
}

class CClientOptions {
public:
    char pad[0xc8];
};
extern CClientOptions* g_ClientOptions;

class CClientExoApp {
public:
    char pad[0x150];
    void* saveLoadProxy;
};
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int AUTOSAVE(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x00660B20
int ScriptCommand::AUTOSAVE(int, int)
{
    Stub* opt = (Stub*)((char*)g_ClientOptions + 0xc8);
    if (opt->GetByte_0xC()) {
        SaveGameMessage msg;
        msg.saveField4 = -1;
        msg.saveField8 = 1;
        reinterpret_cast<ECBase::ECString&>(msg.name).Assign(L"");
        void* proxy = g_clientExoApp->saveLoadProxy;
        Messages::Send(&msg, proxy);
    }
    return 0;
}
