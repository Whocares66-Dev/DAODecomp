// Candidate for 0x00718DC0 GameModeGUI::Clone.

#include "GameMode.h"
#include "GameModeGUI.h"


// FUNCTION: 0x00718DC0
void* GameModeGUI::Clone()
{
    return new GameModeGUI(*this);
}
