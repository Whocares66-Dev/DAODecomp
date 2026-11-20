#include <windows.h>
#include <vector>

class CCArea;

class CCModule {
public:
    CCArea* CurrentArea();
};

class CCParty {
public:
    char pad0[0x234];
    std::vector<unsigned int> activePartyIds;
};

class CClientExoApp {
public:
    CCModule* GetModule();
    CCParty* GetParty();
};

class CVirtualMachine {
public:
    int StackPushInteger(int value);
};

extern CClientExoApp* g_clientExoApp;
extern CVirtualMachine* g_VirtualMachine;

class ClientScriptCommand {
public:
    virtual void vslot00();
    virtual void vslot04();
    virtual void vslot08();
    virtual void vslot0C();
    virtual void vslot10();
    virtual void vslot14();
    virtual void vslot18();
    virtual void vslot1C();
    virtual void vslot20();
    virtual void vslot24();
    virtual void vslot28();
    virtual void vslot2C();
    virtual void vslot30();
    virtual void vslot34();
    virtual void vslot38();
    virtual void unk3C(int value);
    int ISCAMPAIGNLOADED(int commandId, int argumentCount);
};

// FUNCTION: 0x006D84E0
int ClientScriptCommand::ISCAMPAIGNLOADED(int commandId, int argumentCount)
{
    int result = 0;
    if (g_clientExoApp->GetModule() != 0) {
        if (g_clientExoApp->GetModule()->CurrentArea() != 0) {
            CCParty* party = g_clientExoApp->GetParty();
            if (!party->activePartyIds.empty())
                result = 1;
        }
    }
    int ok = g_VirtualMachine->StackPushInteger(result);
    return ok != 0 ? 0 : -0x27e;
}
