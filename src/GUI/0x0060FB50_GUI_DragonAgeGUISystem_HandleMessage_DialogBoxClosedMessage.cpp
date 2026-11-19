namespace Core {
template <class T>
class VectorHelper {
public:
    void VectorRemoveValue(T* value);
};
}

namespace std {
template <class T>
class vector {
public:
    bool empty();
    int pad[4];
};
}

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
    std::vector<void*> fullScreens;
    char pad1[0x1fa - 0x1e4 - 0x10];
    bool dialogBoxUp;

    bool HandleMessage_DialogBoxClosedMessage(void* message);
};
}

// FUNCTION: 0x0060FB50
bool GUI::DragonAgeGUISystem::HandleMessage_DialogBoxClosedMessage(void* message)
{
    int id = 0x1e;
    Core::VectorHelper<void*>* v = (Core::VectorHelper<void*>*)&fullScreens;
    v->VectorRemoveValue((void**)&id);
    if (fullScreens.empty()) {
        GameModeGUI* gui = g_clientExoApp->gameModeController->container->gui;
        if (gui != 0) {
            gui->SetFinished();
        }
    }
    dialogBoxUp = false;
    return true;
}
