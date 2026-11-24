#include "ECBase/ECDynArray.h"
// The exe calls empty() out of line (0x0086BEE0, one folded COMDAT for vectors of 4-byte elements).
template<> bool std::vector<int>::empty() const;


class GameModeGUI {
public:
    void SetFinished();
};

struct GameModeContainer {
    char pad0[0xc];
    GameModeGUI* gui;
};

struct GameModeController {
    char pad0[0x58];
    GameModeContainer* container;
};

class CClientExoApp {
public:
    char pad0[0x114];
    GameModeController* gameModeController;
};

extern CClientExoApp* g_clientExoApp;

namespace GUI {
class DragonAgeGUISystem {
public:
    char pad0[0x1e4];
    ECBase::ECDynArray<int> fullScreens;
    char pad1[0x1fa - 0x1e4 - 0x10];
    bool dialogBoxUp;

    bool HandleMessage_DialogBoxClosedMessage(void* message);
};
}

// FUNCTION: 0x0060FB50
bool GUI::DragonAgeGUISystem::HandleMessage_DialogBoxClosedMessage(void* message)
{
    int id = 0x1e;
    fullScreens.RemoveValue(id);
    if (fullScreens.empty()) {
        GameModeGUI* gui = g_clientExoApp->gameModeController->container->gui;
        if (gui != 0) {
            gui->SetFinished();
        }
    }
    dialogBoxUp = false;
    return true;
}
