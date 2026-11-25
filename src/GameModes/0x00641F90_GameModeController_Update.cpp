#include "Stub.h"

#include "GameMode.h"

class ClientAIMaster {
public:
    void Update();
};

class AIMaster {
public:
    void UpdateObjects();
};

class CClientExoApp {
public:
    char pad0[0xc4];
    ClientAIMaster* clientAIMaster;
    char pad1[0x1ac - 0xc8];
    AIMaster* aiMaster;
};

extern CClientExoApp* g_clientExoApp;

namespace Math {
class SineFade {
public:
    int pad0[3];
    float current;
    char pad1[0x20 - 0x10];
    void Advance(float dt);
};
}

class GameModeController {
public:
    char pad0[0x74];
    GameMode* currentModeObject;
    char pad1[0xb0 - 0x78];
    Math::SineFade roofFade;
    float roofFadeValueCopy;
    void SwitchMode();
    void Update(float dt);
};

// FUNCTION: 0x00641F90
void GameModeController::Update(float dt) {
    ((Stub*)this)->NoOp();
    SwitchMode();
    GameMode* mode = currentModeObject;
    if (mode != 0) {
        if (mode->RunsWorld()) {
            ClientAIMaster* ai = g_clientExoApp->clientAIMaster;
            if (ai != 0) {
                ai->Update();
                g_clientExoApp->aiMaster->UpdateObjects();
            }
        }
    }
    mode = currentModeObject;
    if (mode != 0) {
        mode->Update(dt);
    }
    roofFade.Advance(dt);
    roofFadeValueCopy = roofFade.current;
}
