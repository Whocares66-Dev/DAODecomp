#include <windows.h>

class AIMaster {
public:
    int AddEventDeltaTime(int days, int ms, int a3, int a4, int a5, int a6);
};

class CClientExoApp {
public:
    unsigned int GetGameObjectById(int id);
    char pad0[0x1ac];
    AIMaster* aiMaster;
};

class CVirtualMachine {
public:
    int StackPopObject(int* value);
    int StackPopCommand(int* value);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int ASSIGNFUNCTION(int, int);
    int unk0;
    int unk4;
    int unk8;
};

// FUNCTION: 0x00653C90
int ScriptCommand::ASSIGNFUNCTION(int, int)
{
    int iStack_8 = 0;
    int iStack_4;
    if (g_pVirtualMachine->StackPopObject(&iStack_4) == 0)
        return 0xfffffd81;
    if (g_pVirtualMachine->StackPopCommand(&iStack_8) == 0)
        return 0xfffffd81;
    if (g_clientExoApp->GetGameObjectById(iStack_4) != 0)
        g_clientExoApp->aiMaster->AddEventDeltaTime(0, 0, unk8, iStack_4, 1, iStack_8);
    return 0;
}
