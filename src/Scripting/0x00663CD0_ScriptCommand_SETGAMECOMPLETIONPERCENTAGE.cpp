#include <windows.h>

namespace GUI {
class GUICharacterRecord {
public:
    void ForScript_SetGameCompletionPercentage(float);
};
}

class GuiSystem {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual GUI::GUICharacterRecord* vf60(int);
};

struct ClientExoApp {
    char pad0[0x158];
    GuiSystem* guiSystem;
};

class CVirtualMachine {
public:
    int StackPopFloat(float* value);
};

extern CVirtualMachine* g_pVirtualMachine;
extern ClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int SETGAMECOMPLETIONPERCENTAGE(int, int);
};

// FUNCTION: 0x00663CD0
int ScriptCommand::SETGAMECOMPLETIONPERCENTAGE(int, int)
{
    float v = 0.0f;
    if (g_pVirtualMachine->StackPopFloat(&v) == 0)
        return -639;
    GuiSystem* gui = g_clientExoApp->guiSystem;
    if (gui != 0) {
        GUI::GUICharacterRecord* rec = gui->vf60(0);
        if (rec != 0)
            rec->ForScript_SetGameCompletionPercentage(v);
    }
    return 0;
}
