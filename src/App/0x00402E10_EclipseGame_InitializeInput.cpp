// Candidate for 0x00402E10 EclipseGame::InitializeInput.

#include "Input/DeviceStates.h"  // verified class header (tools/adopt.py)
namespace Input {

}

#include "EclipseGame.h"


// FUNCTION: 0x00402E10
bool EclipseGame::InitializeInput()
{
    Input::DeviceStates::Get();
    return true;
}
