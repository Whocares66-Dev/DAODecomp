#include <windows.h>

#include <LocString.h>


class CVirtualMachine {
public:
    int StackPopInteger(unsigned int* value);
    int StackPopObject(int* value);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptBackend {
public:
    void ForScript_SetFollowerApprovalDescription(int obj, LocString* text);
};

class CCParty : public ScriptBackend {
public:
};

class CClientExoApp {
public:
    CCParty* GetParty();
};

extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int SETFOLLOWERAPPROVALDESCRIPTION(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x00661250
int ScriptCommand::SETFOLLOWERAPPROVALDESCRIPTION(int, int)
{
    int obj;
    unsigned int id;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&id) == 0)
        return -639;
    CCParty* party = g_clientExoApp->GetParty();
    if (party != 0) {
        LocString loc(id);
        party->ForScript_SetFollowerApprovalDescription(obj, &loc);
    }
    return 0;
}
