#include "GUI/DragonAgeGUISystem.h"

// FUNCTION: 0x0060F3C0
bool GUI::DragonAgeGUISystem::HandleMessage_SelectPreviousCharacterMessage(const ::SelectPreviousCharacterMessage& message)
{
    SelectAdjacentCharacter(-1);
    return true;
}
