#include <windows.h>

class Orders {
public:
    void UseAbility(unsigned int id, void* arr, int unused, void* ev, float* vec);
};

class GameModeController {
public:
    int GetGameMode();
    char pad0[0xac];
    Orders* orders;
};

class CClientExoApp {
public:
    char pad0[0x114];
    GameModeController* gameModeController;
};

class CVirtualMachine {
public:
    int StackPopObject(void* out);
    int StackPopInteger(unsigned int* out);
    int StackPopVector(float* v);
};

extern CVirtualMachine* g_VirtualMachine;
extern CClientExoApp* g_clientExoApp;

__declspec(align(16)) struct AlignedVec {
    float x, y, z, w;
};

class ClientScriptCommand {
public:
    int PERFORMABILITY(int commandId, int argumentCount);
};

// FUNCTION: 0x006D4480
int ClientScriptCommand::PERFORMABILITY(int commandId, int argumentCount)
{
    AlignedVec vec;
    vec.x = 0.0f;
    vec.y = 0.0f;
    vec.z = 0.0f;
    unsigned int id = 0;
    void* arr = (void*)0xffffffff;
    void* ev = (void*)0xffffffff;
    if (g_VirtualMachine->StackPopObject(&arr) == 0)
        return -0x27f;
    if (g_VirtualMachine->StackPopInteger(&id) == 0)
        return -0x27f;
    if (g_VirtualMachine->StackPopObject(&ev) == 0)
        return -0x27f;
    if (g_VirtualMachine->StackPopVector(&vec.x) == 0)
        return -0x27f;
    GameModeController* gmc = g_clientExoApp->gameModeController;
    if (gmc != 0) {
        if (gmc->GetGameMode() != 0) {
            g_clientExoApp->gameModeController->orders->UseAbility(id, arr, -1, ev, &vec.x);
        }
    }
    return 0;
}
