#include "GUI/DragonAgeGUISystem.h"


// FUNCTION: 0x00606790
bool GUI::DragonAgeGUISystem::HandleMessage_HideJournalGUIMessage(const ::GUI::HideJournalGUIMessage& message)
{
    CloseScene(9);
    return true;
}
