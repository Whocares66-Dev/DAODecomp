// Candidate for 0x00402E10 EclipseGame::InitializeInput.

namespace Input {
class DeviceStates {
public:
    static void* Get();
};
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
