#include "GUI/DragonAgeGUISystem.h"
#include "SetFullScreenGUIMessage.h"  // verified class header (tools/adopt.py)

#include "CCParty.h"


#include "CClientExoApp.h"




namespace Messages {
bool Send(void* param_1, void* param_2);
}



// FUNCTION: 0x0060B430
bool GUI::DragonAgeGUISystem::HandleMessage_GoToGuiWithFollowerMessage(const ::GUI::GoToGuiWithFollowerMessage& message_)
{
    void* message = (void*)&message_;
    int* m = (int*)message;
    if (g_clientExoApp->GetParty()->IsInPartyPool(m[8])) {
        SetFollowerForGui(m[8]);
        Messages::Send(&SetFullScreenGUIMessage(*(ECBase::ECString*)((char*)message + 4)), this);
    }
    return true;
}

