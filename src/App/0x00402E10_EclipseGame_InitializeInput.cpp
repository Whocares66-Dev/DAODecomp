// Candidate for 0x00402E10 EclipseGame::InitializeInput.

#include "Input/DeviceStates.h"  // verified class header (tools/adopt.py)
namespace Input {

}

class EclipseGame {
public:
    bool InitializeInput();
};

// FUNCTION: 0x00402E10
bool EclipseGame::InitializeInput()
{
    Input::DeviceStates::Get();
    return true;
}
