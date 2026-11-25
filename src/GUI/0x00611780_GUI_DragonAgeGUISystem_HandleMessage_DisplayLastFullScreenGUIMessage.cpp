// Candidate for 0x00611780 GUI::DragonAgeGUISystem::HandleMessage_DisplayLastFullScreenGUIMessage.

#include "GUI/DragonAgeGUISystem.h"
#include "CClientExoApp.h"





// FUNCTION: 0x00611780
bool GUI::DragonAgeGUISystem::HandleMessage_DisplayLastFullScreenGUIMessage(const ::DisplayLastFullScreenGUIMessage& message_)
{
    int message = (int)&message_;
    g_clientExoApp->SetGameMode(3, 0, 0);
    ShowOnlyFullScreen(lastRingFullScreen);
    return true;
}
