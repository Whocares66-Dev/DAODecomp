#include <windows.h>

namespace std {
class wstring {
public:
    wchar_t pad[14];
    wstring();
    ~wstring();
};
}

class CVirtualMachine {
public:
    int StackPopInteger(int* value);
    int StackPopString(std::wstring* value);
};

extern CVirtualMachine* g_pVirtualMachine;

namespace GUI {
class GUIChampionshipScoreboard {
public:
    void ForScript_SetChampionshipScoreboardEntry(int id, std::wstring* s, bool a, bool b);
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
    virtual GUI::GUIChampionshipScoreboard* vf60(int);
};

class CClientExoApp {
public:
    char pad0[0x158];
    GuiSystem* guiSystem;
};

extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int SETCHAMPIONSHIPSCOREBOARDENTRY(int, int);
};

// FUNCTION: 0x00663380
int ScriptCommand::SETCHAMPIONSHIPSCOREBOARDENTRY(int, int)
{
    int id = -1;
    if (g_pVirtualMachine->StackPopInteger(&id) == 0)
        return -639;
    std::wstring s;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return -639;
    int a = 0;
    if (g_pVirtualMachine->StackPopInteger(&a) == 0)
        return -639;
    int b = 0;
    if (g_pVirtualMachine->StackPopInteger(&b) == 0)
        return -639;
    GuiSystem* gui = g_clientExoApp->guiSystem;
    if (gui != 0) {
        GUI::GUIChampionshipScoreboard* sb = gui->vf60(0x19);
        if (sb != 0)
            sb->ForScript_SetChampionshipScoreboardEntry(id, &s, a != 0, b != 0);
    }
    return 0;
}
