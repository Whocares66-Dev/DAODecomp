#include <windows.h>

class CVirtualMachine {
public:
    int StackPopObject(void* out);
    int StackPushObject(int value);
};

extern CVirtualMachine* g_VirtualMachine;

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
    int GETATTACKTARGET(int commandId, int argumentCount);
};

// FUNCTION: 0x006D75B0
int ClientScriptCommand::GETATTACKTARGET(int commandId, int argumentCount)
{
    unsigned int id = 0xffffffff;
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
