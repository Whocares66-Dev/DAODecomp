#include <windows.h>

namespace std {
template<class T> class vector {
public:
    int pad[4];
    vector(unsigned int n);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

class ScriptArray {
public:
    int pad[2];
    ScriptArray(void* intVector);
    ~ScriptArray();
};

class CCCreatureStats {
public:
    void ForScript_GetConditionedAbilities(std::vector<unsigned int>* out, int conditions);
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
    int StackPushArray(ScriptArray* param);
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
void operator_delete(void* p);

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
    std::vector<unsigned int> abilities(0);
    if (creature != 0) {
        CCCreatureStats* b = creature->attr.Get();
        b->ForScript_GetConditionedAbilities(&abilities, conditions);
    }
    p = new ScriptArray(&abilities);
    if (g_pVirtualMachine->StackPushArray(p) == 0)
        return -638;
    if (p != 0) {
        p->~ScriptArray();
        operator_delete(p);
    }
    return 0;
}
