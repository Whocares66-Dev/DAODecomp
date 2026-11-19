#include <windows.h>

class CVirtualMachine {
public:
    int StackPopInteger(int* value);
};

extern CVirtualMachine* g_pVirtualMachine;

class PartyPickerGuiStatus {
public:
    virtual void vfunc0();
    virtual void vfunc1();
    virtual void vfunc2();
    virtual void vfunc3();
    virtual void vfunc4();
    virtual void vfunc5();
    virtual void vfunc6();
    virtual void vfunc7();
    virtual void vfunc8();
    virtual void vfunc9();
    virtual void vfunc10();
    virtual void vfunc11();
    virtual void vfunc12();
    virtual void vfunc13();
    virtual void vfunc14();
    virtual void vfunc15();
    virtual void vfunc16();
    virtual void vfunc17();
    virtual void vfunc18();
    virtual void vfunc19();
    virtual void vfunc20();
    virtual void SetStatus(int status);
};

class CCParty {
public:
    char pad0[0x74];
    PartyPickerGuiStatus partyPickerGuiStatus;
};

class CClientExoApp {
public:
    CCParty* GetParty();
};

extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int SETPARTYPICKERGUISTATUS(int, int);
};

// FUNCTION: 0x00663660
int ScriptCommand::SETPARTYPICKERGUISTATUS(int, int)
{
    int status = 0;
    if (g_pVirtualMachine->StackPopInteger(&status) == 0)
        return -639;
    CCParty* party = g_clientExoApp->GetParty();
    party->partyPickerGuiStatus.SetStatus(status);
    return 0;
}
