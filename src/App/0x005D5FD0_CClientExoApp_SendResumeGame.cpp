#include "ResumeGameMessage.h"  // verified class header (tools/adopt.py)
namespace Messages {


bool Send(void* msg, void* proxy);
}

class SaveLoadProxy;

#include "CClientExoApp.h"





// FUNCTION: 0x005D5FD0
void SendResumeGame()
{
    g_clientExoApp->unk204 = 1;
    ResumeGameMessage msg;
    SaveLoadProxy* proxy = g_clientExoApp->saveLoadProxy;
    Messages::Send(&msg, proxy);
}
