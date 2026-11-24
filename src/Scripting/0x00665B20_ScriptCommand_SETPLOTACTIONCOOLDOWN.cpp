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

class ArmyControl {
public:
    void ForScript_SetPlotActionCooldown(unsigned int id, float cooldown, int a, int b, int c, std::wstring str);
};

class CCModule {
public:
    char pad0[0x494];
    ArmyControl* armyControl;
};

class CClientExoApp {
public:
    CCModule* GetModule();
};

extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int unk0;
    int unk4;
    int mode;
    int SETPLOTACTIONCOOLDOWN(int, int argc);
};

// FUNCTION: 0x00665B20
int ScriptCommand::SETPLOTACTIONCOOLDOWN(int, int argc)
{
    int id;
    float cooldown;
    int a;
    int c;
    if (g_pVirtualMachine->StackPopInteger(&id) == 0)
        return -639;
    cooldown = 0.0f;
    if (g_pVirtualMachine->StackPopFloat(&cooldown) == 0)
        return -639;
    a = 0;
    if (g_pVirtualMachine->StackPopInteger(&a) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopObject(&c) == 0)
        return -639;
    std::wstring s;
    if (argc >= 5) {
        if (g_pVirtualMachine->StackPopString(&s) == 0)
            return -639;
    }
    ArmyControl* backend = g_clientExoApp->GetModule()->armyControl;
    if (backend != 0) {
        backend->ForScript_SetPlotActionCooldown(id, cooldown, a, mode, c, s);
    }
    return 0;
}
