#include "GameModeGUI.h"
// Candidate for 0x007180E0 GameModeGUI::HandleMessage_AreaTransitionMessage.

#include "WorldMap.h"


#include "CClientExoApp.h"




// FUNCTION: 0x007180E0
bool GameModeGUI::HandleMessage_AreaTransitionMessage(const ::AreaTransitionMessage& messageRef)
{
    char* msg = (char*)&messageRef;
    WorldMap* wm = g_clientExoApp->GetWorldMap();
    if (wm != 0) {
        wm->BeginTravelFromAreaTransition(msg + 4, *(int*)(msg + 0x20));
    }
    return true;
}
