#include "ResumeGameMessage.h"  // verified class header (tools/adopt.py)
namespace Messages {


bool Send(void* msg, void* proxy);
}

class SaveLoadProxy;

class CClientExoApp {
public:
    char pad0[0x150];
    SaveLoadProxy* saveLoadProxy;
    char pad1[0x204 - 0x154];
    int unk204;
};

extern CClientExoApp* g_clientExoApp;



// FUNCTION: 0x005D5FD0
void SendResumeGame()
{
    g_clientExoApp->unk204 = 1;
    ResumeGameMessage msg;
    SaveLoadProxy* proxy = g_clientExoApp->saveLoadProxy;
    Messages::Send(&msg, proxy);
}
