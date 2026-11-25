#include "ClientScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>

class CCombatInfo {
public:
    int unk0;
    int targetId;
};

class CCombatData {
public:
    char pad0[0xc60];
    CCombatInfo* attackInfo;
};

class CScriptObject {
public:
    virtual void vslot00();
    virtual void vslot04();
    virtual void vslot08();
    virtual void vslot0C();
    virtual CCombatData* GetCombatData();
    int pad4[0x94];
    int unk254;
};

class CClientExoApp {
public:
    CScriptObject* GetObjectById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;



// FUNCTION: 0x006D75B0
int ClientScriptCommand::GETATTACKTARGET(int commandId, int argumentCount)
{
    int id = 0xffffffff;
    int value = -1;
    if (g_VirtualMachine->StackPopObject(&id) == 0)
        return -0x27f;
    CScriptObject* obj = g_clientExoApp->GetObjectById(id);
    if (obj != 0) {
        if (commandId == 0x86)
            value = obj->unk254;
        CCombatData* cd = obj->GetCombatData();
        if (cd != 0 && commandId == 0x70 && cd->attackInfo != 0)
            value = cd->attackInfo->targetId;
    }
    return g_VirtualMachine->StackPushObject(value) != 0 ? 0 : -0x27e;
}
