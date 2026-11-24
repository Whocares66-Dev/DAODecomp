#include "ScriptArray.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"

class CCAreaOfEffectObject {
public:
    int GetCreaturesInside(ECBase::ECDynArray<unsigned int>* out);
};

class CCModule {
public:
    void GetObjectsInAreaByTag(ECBase::ECString* tag, void* area, ECBase::ECDynArray<unsigned int>* out);
};

class CClientExoApp {
public:
    void* GetAreaById(unsigned int id);
    CCAreaOfEffectObject* GetAreaOfEffectObjectById(unsigned int id);
    CCModule* GetModule();
};

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* out);
    int StackPopString(ECBase::ECString* out);
    int StackPushArray(const ScriptArray* array);
};

extern CVirtualMachine* g_VirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ClientScriptCommand {
public:
    int GETOBJECTSINAREA(int commandId, int argumentCount);
};

// FUNCTION: 0x006DB040
int ClientScriptCommand::GETOBJECTSINAREA(int commandId, int argumentCount)
{
    unsigned int areaId;
    if (g_VirtualMachine->StackPopObject(&areaId) == 0)
        return -0x27f;
    ECBase::ECDynArray<unsigned int>* target = 0;
    ECBase::ECDynArray<unsigned int> objects;
    if (commandId == 0xa2) {
        ECBase::ECString tag;
        if (argumentCount > 1 && g_VirtualMachine->StackPopString(&tag) == 0)
            return -0x27f;
        void* area = g_clientExoApp->GetAreaById(areaId);
        if (area != 0) {
            if (tag.empty())
                target = (ECBase::ECDynArray<unsigned int>*)((char*)area + 0x690);
            else
                g_clientExoApp->GetModule()->GetObjectsInAreaByTag(&tag, area, &objects);
        }
    } else {
        CCAreaOfEffectObject* aoe = g_clientExoApp->GetAreaOfEffectObjectById(areaId);
        if (aoe != 0)
            aoe->GetCreaturesInside(&objects);
    }
    if (target == 0)
        target = &objects;
    ScriptArray* arr = new ScriptArray(target);
    if (g_VirtualMachine->StackPushArray(arr) == 0)
        return -0x27e;
    delete arr;
    return 0;
}
