#include <windows.h>

namespace GUI {
class DragonAgeGUISystem {
public:
    void SetGuiHighlight(unsigned int index, bool highlight, int arg);
};
}

class CVirtualMachine {
public:
    int StackPopInteger(int* value);
};

extern CVirtualMachine* g_pVirtualMachine;

class CClientExoApp {
public:
    char pad0[0x158];
    GUI::DragonAgeGUISystem* guiSystem;
};

extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int HIGHLIGHTGUIELEMENT(int, int);
};

// FUNCTION: 0x00663D30
int ScriptCommand::HIGHLIGHTGUIELEMENT(int param_1, int param_2)
{
    int a;
    int b;
    if (g_pVirtualMachine->StackPopInteger(&a) == 0)
        return -639;
    b = 0;
    if (param_2 > 1) {
        if (g_pVirtualMachine->StackPopInteger(&b) == 0)
            return -639;
    }
    GUI::DragonAgeGUISystem* gui = g_clientExoApp->guiSystem;
    if (gui != 0)
        gui->SetGuiHighlight((unsigned int)a, true, b);
    return 0;
}
