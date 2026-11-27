#include "CClientExoApp.h"
#include "ResumeGameMessage.h"
namespace Messages { bool Send(void* message, void* proxy); }

// From src/App/0x005D4A50_CClientExoApp_StaticClassInfo.cpp
// FUNCTION: 0x005D4A50
DAO_IMPLEMENT_CLASS_INFO(CClientExoApp, SmartData::SmartObject::StaticClassInfo())

// From src/App/0x005D5FD0_CClientExoApp_SendResumeGame.cpp
// FUNCTION: 0x005D5FD0
void CClientExoApp::SendResumeGame()
{
    g_clientExoApp->unk204 = 1;
    ResumeGameMessage msg;
    SaveLoadProxy* proxy = g_clientExoApp->saveLoadProxy;
    Messages::Send(&msg, proxy);
}
