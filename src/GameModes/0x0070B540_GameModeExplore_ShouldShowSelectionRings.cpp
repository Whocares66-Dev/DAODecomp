// Candidate for 0x0070B540 GameModeExplore::ShouldShowSelectionRings. Check: python tools/daocheck.py <this file>

class CameraControllerExplore {
public:
    virtual void vf0(); virtual void vf1(); virtual void vf2(); virtual void vf3();
    virtual void vf4(); virtual void vf5(); virtual void vf6(); virtual void vf7();
    virtual void vf8(); virtual void vf9(); virtual void vf10(); virtual void vf11();
    virtual void vf12(); virtual void vf13(); virtual void vf14();
    virtual bool IsTacticalCamera();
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

class Input {
public:
    static Input* Get();
    bool IsDown(int* key);
};

class GameModeExplore {
public:
    virtual void vf0(); virtual void vf1(); virtual void vf2(); virtual void vf3();
    virtual void vf4(); virtual void vf5(); virtual void vf6(); virtual void vf7();
    virtual void vf8(); virtual void vf9(); virtual void vf10(); virtual void vf11();
    virtual void vf12(); virtual void vf13(); virtual void vf14(); virtual void vf15();
    virtual int ShouldShowSelectionRings();
    int pad0[0x16];
    int modeNumber;
};

// FUNCTION: 0x0070B540
int GameModeExplore::ShouldShowSelectionRings()
{
    if (modeNumber != 1) {
        if (!g_clientExoApp->gameModeController->cameraController->IsTacticalCamera()) {
            int key = 0x3a;
            if (!Input::Get()->IsDown(&key))
                return 0;
        }
    }
    return 1;
}
