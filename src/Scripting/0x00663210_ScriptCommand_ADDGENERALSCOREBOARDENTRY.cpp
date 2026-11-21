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

class CClientExoApp {
public:
    char pad0[0x158];
    int* guiSystem;
};

extern CClientExoApp* g_clientExoApp;

namespace GUI { class GUIGeneralScoreboard {
public:
    void ForScript_AddGeneralScoreboardEntry(std::wstring* name, int a, int b, int c, bool d, bool e);
};

}
class ScriptCommand {
public:
    int ADDGENERALSCOREBOARDENTRY(int, int);
};

// FUNCTION: 0x00663210
int ScriptCommand::ADDGENERALSCOREBOARDENTRY(int, int)
{
    std::wstring name;
    int v[5];
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return -639;
    v[3] = 0;
    if (g_pVirtualMachine->StackPopInteger(&v[3]) == 0)
        return -639;
    v[1] = 0;
    if (g_pVirtualMachine->StackPopInteger(&v[1]) == 0)
        return -639;
    v[0] = 0;
    if (g_pVirtualMachine->StackPopInteger(&v[0]) == 0)
        return -639;
    v[2] = 0;
    if (g_pVirtualMachine->StackPopInteger(&v[2]) == 0)
        return -639;
    v[4] = 0;
    if (g_pVirtualMachine->StackPopInteger(&v[4]) == 0)
        return -639;
    int* gs = g_clientExoApp->guiSystem;
    if (gs != 0) {
        void* sb = ((void* (__thiscall*)(void*, int))((*(void***)gs)[24]))(gs, 0x18);
        if (sb != 0)
            ((GUI::GUIGeneralScoreboard*)sb)->ForScript_AddGeneralScoreboardEntry(&name, v[3], v[1], v[0], v[2] != 0, v[4] != 0);
    }
    return 0;
}

