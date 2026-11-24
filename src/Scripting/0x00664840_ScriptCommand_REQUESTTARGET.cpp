#include <windows.h>
#include <string>
template<> std::basic_string<wchar_t>::basic_string();
template<> std::basic_string<wchar_t>::basic_string(const std::basic_string<wchar_t>&);
template<> std::basic_string<wchar_t>::~basic_string();



class CVirtualMachine {
public:
    int StackPopInteger(int* value);
    int StackPopFloat(float* value);
    int StackPopString(std::wstring* out);
    int StackPopObject(int* out);
};

extern CVirtualMachine* g_pVirtualMachine;

class GameModeExplore {
public:
    void BeginScriptTargeting(int a0, float a1, float a2, int a3, int a4, int a5, std::wstring a6);
};

class GameModeController {
public:
    char pad0[0x58];
    GameModeExplore** modes;
    int GetGameMode();
};

class CClientExoApp {
public:
    char pad0[0x114];
    GameModeController* gameModeController;
};

extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int REQUESTTARGET(int, int);
    int unk0;
    int unk4;
    int unk8;
};

// FUNCTION: 0x00664840
int ScriptCommand::REQUESTTARGET(int, int argc)
{
    int a0;
    float a1;
    float a2;
    int a3;
    int a5;
    if (g_pVirtualMachine->StackPopInteger(&a0) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopFloat(&a1) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopFloat(&a2) == 0)
        return -639;
    a3 = 0;
    if (g_pVirtualMachine->StackPopInteger(&a3) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopObject(&a5) == 0)
        return -639;
    std::wstring s;
    if (argc >= 5) {
        if (g_pVirtualMachine->StackPopString(&s) == 0)
            return -639;
    }
    int gm = g_clientExoApp->gameModeController->GetGameMode();
    if (gm == 0) {
        GameModeController* controller = g_clientExoApp->gameModeController;
        GameModeExplore* ex = controller->modes[0];
        ex->BeginScriptTargeting(a0, a1, a2, a3, unk8, a5, s);
    } else if (gm == 1) {
        GameModeExplore** modes = g_clientExoApp->gameModeController->modes;
        GameModeExplore* ex = modes[1];
        ex->BeginScriptTargeting(a0, a1, a2, a3, unk8, a5, s);
    }
    return 0;
}
