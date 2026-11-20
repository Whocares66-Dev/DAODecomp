#include <windows.h>

class CVirtualMachine {
public:
    int StackPopFloat(float* value);
};

class CameraControllerExplore {
public:
    char pad0[0x50];
    float scriptZoomTarget;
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

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int SETCAMERAZOOM(int, int);
};

static __forceinline float Clamp01(float x)
{
    if (x > 0.0f) {
        if (x < 1.0f)
            return x;
        return 1.0f;
    }
    return 0.0f;
}

// FUNCTION: 0x00666790
int ScriptCommand::SETCAMERAZOOM(int, int)
{
    float v;
    if (g_pVirtualMachine->StackPopFloat(&v) == 0)
        return -639;
    CameraControllerExplore* cam = g_clientExoApp->gameModeController->cameraController;
    if (cam != 0) {
        if (v > 0.0f) {
            if (v < 1.0f) {
                cam->scriptZoomTarget = (volatile float&)v * 2.0 - 1.0;
                return 0;
            }
            v = 1.0f;
        } else {
            v = 0.0f;
        }
        cam->scriptZoomTarget = (v + v) - 1.0;
    }
    return 0;
}
