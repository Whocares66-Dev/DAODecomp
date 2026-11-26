#include "SmartData/Attribute.h"
#include "CScriptEvent.h"
#include "CClientExoApp.h"
#include "AIMaster.h"
// Candidate for 0x007FCF60 GUI::GUICharGenBase::HandleMessage_AutoLevelUpMessage.



class CCModule {
public:
    int pad0;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr4;
};









extern CClientExoApp* g_clientExoApp;

namespace GUI {
class GUICharGenBase {
public:
    bool HandleMessage_AutoLevelUpMessage(int* message);
};
}

// FUNCTION: 0x007FCF60
bool GUI::GUICharGenBase::HandleMessage_AutoLevelUpMessage(int* message)
{
    CCModule* mod = g_clientExoApp->GetModule();
    int creator = mod->attr4.Get();
    CScriptEvent* ev = new CScriptEvent();
    ev->creator = creator;
    ev->SetObject(0, message[1]);
    ev->type = 0x38;
    AIMaster* ai = (AIMaster*)g_clientExoApp->aiMaster;
    ai->DeliverNow(creator, creator, 10, ev);
    return true;
}
