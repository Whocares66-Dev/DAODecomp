#include <windows.h>
#include "SaveGameMessage.h"  // verified class header (tools/adopt.py)
// Keep the message's legacy string declaration separate from the VC8 STL.
#define std NativeStd
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#undef std

namespace Messages {
bool Send(void* param_1, void* param_2);
}

class CClientExoApp {
public:
    char pad0[0x150];
    void* saveLoadProxy;
};

extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int SAVEGAMEPOSTCAMPAIGN(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x00660BE0
int ScriptCommand::SAVEGAMEPOSTCAMPAIGN(int, int)
{
    SaveGameMessage msg;
    msg.saveField4 = -1;
    msg.saveField8 = 3;
    reinterpret_cast<ECBase::ECString&>(msg.name).Assign(L"");
    void* proxy = g_clientExoApp->saveLoadProxy;
    Messages::Send(&msg, proxy);
    return 0;
}
