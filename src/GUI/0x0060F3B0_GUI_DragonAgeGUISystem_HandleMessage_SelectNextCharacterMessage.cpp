#include "GUI/DragonAgeGUISystem.h"

// FUNCTION: 0x0060F3B0
bool GUI::DragonAgeGUISystem::HandleMessage_SelectNextCharacterMessage(const ::SelectNextCharacterMessage& message)
{
    SelectAdjacentCharacter(1);
    return true;
}
