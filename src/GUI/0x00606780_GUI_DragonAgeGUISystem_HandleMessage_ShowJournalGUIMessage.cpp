#include "GUI/DragonAgeGUISystem.h"
#include "GUI/GUIScene.h"

// FUNCTION: 0x00606780
bool GUI::DragonAgeGUISystem::HandleMessage_ShowJournalGUIMessage(const ::GUI::ShowJournalGUIMessage& message)
{
    ShowScene(9);
    return true;
}
