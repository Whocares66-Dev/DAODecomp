#include "ScriptArray.h"
#include "ECBase/ECDynArray.h"

class CVirtualMachine {
public:
    int StackPopObject(void* out);
    int StackPopInteger(int* out);
    int StackPushArray(const ScriptArray* array);
};

extern CVirtualMachine* g_pVirtualMachine;

class CCCreature {
public:
    ECBase::ECDynArray<unsigned int> ForScript_GetPerceivedCreatureList(int mode);
};

class CCObject {
public:
    virtual void vslot00();
    virtual void vslot04();
    virtual void vslot08();
    virtual void vslot0C();
    virtual CCCreature* GetBackend();
};

class CClientExoApp {
public:
    CCObject* GetObjectById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int GETPERCEIVEDCREATURELIST(int commandId, int argumentCount);
};

// FUNCTION: 0x00670D40
int ScriptCommand::GETPERCEIVEDCREATURELIST(int commandId, int argumentCount)
{
    unsigned int objectId;
    int mode;
    if (g_pVirtualMachine->StackPopObject(&objectId) == 0)
        return -0x27f;
    if (g_pVirtualMachine->StackPopInteger(&mode) == 0)
        return -0x27f;
    ECBase::ECDynArray<unsigned int> list;
    CCObject* obj = g_clientExoApp->GetObjectById(objectId);
    if (obj != 0) {
        if (obj->GetBackend() != 0) {
            list = obj->GetBackend()->ForScript_GetPerceivedCreatureList(mode);
        }
    }
    ScriptArray* arr = new ScriptArray(&list);
    if (g_pVirtualMachine->StackPushArray(arr) == 0)
        return -0x27e;
    delete arr;
    return 0;
}

