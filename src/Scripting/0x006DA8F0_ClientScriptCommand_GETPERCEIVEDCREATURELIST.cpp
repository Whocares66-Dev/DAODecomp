#include "ScriptArray.h"
#include "ECBase/ECDynArray.h"

class CVirtualMachine {
public:
    int StackPopObject(void* out);
    int StackPopInteger(int* out);
    int StackPushArray(const ScriptArray* array);
};

extern CVirtualMachine* g_VirtualMachine;

class CCCreature {
public:
    ECBase::ECDynArray<unsigned int> ForScript_GetPerceivedCreatureList(int mode);
};

class CClientObject {
public:
    virtual void vslot00();
    virtual void vslot04();
    virtual void vslot08();
    virtual void vslot0C();
    virtual CCCreature* GetBackend();
};

class CClientExoApp {
public:
    CClientObject* GetObjectById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class ClientScriptCommand {
public:
    int GETPERCEIVEDCREATURELIST(int commandId, int argumentCount);
};

// FUNCTION: 0x006DA8F0
int ClientScriptCommand::GETPERCEIVEDCREATURELIST(int commandId, int argumentCount)
{
    unsigned int objectId;
    int mode;
    if (g_VirtualMachine->StackPopObject(&objectId) == 0)
        return -0x27f;
    if (g_VirtualMachine->StackPopInteger(&mode) == 0)
        return -0x27f;
    ECBase::ECDynArray<unsigned int> list;
    CClientObject* obj = g_clientExoApp->GetObjectById(objectId);
    if (obj != 0) {
        if (obj->GetBackend() != 0) {
            list = obj->GetBackend()->ForScript_GetPerceivedCreatureList(mode);
        }
    }
    ScriptArray* arr = new ScriptArray(&list);
    if (g_VirtualMachine->StackPushArray(arr) == 0)
        return -0x27e;
    delete arr;
    return 0;
}

