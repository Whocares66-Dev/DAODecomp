#include "ScriptArray.h"
#include "ECBase/ECDynArray.h"

class CCCreatureStats {
public:
    void ForScript_GetConditionedAbilities(ECBase::ECDynArray<int>* out, int conditions);
};

namespace SmartData {
class Attribute {
public:
    CCCreatureStats* Get();
};
}

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* value);
    int StackPopInteger(int* value);
    int StackPushArray(const ScriptArray* array);
};

class CClientExoApp {
public:
    int GetCreatureById(unsigned int id);
};

class CCCreature {
public:
    int pad0[0x7c4 / 4];
    SmartData::Attribute attr;
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int GETCONDITIONEDABILITIES(int, int);
};

// FUNCTION: 0x006743A0
int ScriptCommand::GETCONDITIONEDABILITIES(int, int)
{
    unsigned int creatureId;
    int conditions;
    ScriptArray* p;
    if (g_pVirtualMachine->StackPopObject(&creatureId) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&conditions) == 0)
        return -639;
    CCCreature* creature = (CCCreature*)g_clientExoApp->GetCreatureById(creatureId);
    ECBase::ECDynArray<int> abilities;
    if (creature != 0) {
        CCCreatureStats* b = creature->attr.Get();
        b->ForScript_GetConditionedAbilities(&abilities, conditions);
    }
    p = new ScriptArray(&abilities);
    if (g_pVirtualMachine->StackPushArray(p) == 0)
        return -638;
    delete p;
    return 0;
}
