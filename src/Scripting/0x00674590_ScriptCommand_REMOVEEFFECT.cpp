#include "EffectMatcherVector.h"
#include "EffectsHolder.h"

class EngineStruct {
public:
    virtual ~EngineStruct();
    int pad4[7];
    int unk20;
    int pad24;
    int kind;
};

class GameObject {
public:
    virtual void* vf00();
    virtual void* vf04();
    virtual void* vf08();
    virtual void* vf0C();
    virtual void* vf10();
    virtual void* vf14();
    virtual void* vf18();
    virtual void* vf1C();
    virtual void* vf20();
    virtual void* vf24();
    virtual void* vf28();
    virtual void* vf2C();
    virtual void* vf30();
    virtual void* vf34();
    virtual void* vf38();
    virtual EffectsHolder* GetEffectsHolder();
};

class CClientExoApp {
public:
    unsigned int GetGameObjectById(int id);
};

namespace EffectPredicates {
class EffectMatcher {
public:
    static bool __stdcall IdIs(void* effect, int id);
};
}

class CVirtualMachine {
public:
    int StackPopObject(int* out);
    int StackPopEngineStructure(int type, EngineStruct** out);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int REMOVEEFFECT(int, int);
};

// FUNCTION: 0x00674590
int ScriptCommand::REMOVEEFFECT(int, int)
{
    int objId;
    EngineStruct* obj = 0;
    if (g_pVirtualMachine->StackPopObject(&objId) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopEngineStructure(3, &obj) == 0)
        return -639;
    GameObject* go = (GameObject*)g_clientExoApp->GetGameObjectById(objId);
    EffectsHolder* h = go->GetEffectsHolder();
    if (h != 0)
    {
        if (obj != 0)
        {
            if (obj->kind != 6 && obj->kind != 5)
            {
                h->RemoveMatchingEffects(&EffectMatcherVector((EffectMatcher::Fn)&EffectPredicates::EffectMatcher::IdIs, obj->unk20, false), false);
            }
        }
    }
    if (obj != 0)
    {
        delete obj;
    }
    return 0;
}
