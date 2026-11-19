class CameraControllerExplore {
public:
    char pad0[0x26];
    unsigned char blocked;
};

class GameModeController {
public:
    char pad0[0x60];
    CameraControllerExplore* cameraController;
};

class CClientExoApp {
public:
    char pad0[0x114];
    GameModeController* gameModeController;
};

extern CClientExoApp* g_clientExoApp;

class CameraRig {
public:
    void FlagControllerBlocked();
};

// FUNCTION: 0x006C2930
void CameraRig::FlagControllerBlocked()
{
    CameraControllerExplore* pCVar1 = g_clientExoApp->gameModeController->cameraController;
    if (pCVar1 != 0) {
        pCVar1->blocked = 1;
    }
}
