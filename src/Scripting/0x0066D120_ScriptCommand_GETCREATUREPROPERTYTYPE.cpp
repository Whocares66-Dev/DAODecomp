#include <windows.h>

namespace SmartData {
class Attribute {
public:
    char* Get();
};
}

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* value);
    int StackPopInteger(int* value);
    int StackPushInteger(int value);
};

class CClientExoApp {
public:
    int GetCreatureById(unsigned int id);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class CreatureProperties {
public:
    int ForScript_GetCreaturePropertyType(int prop);
};

class ScriptCommand {
public:
    int GETCREATUREPROPERTYTYPE(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x0066D120
int ScriptCommand::GETCREATUREPROPERTYTYPE(int, int)
{
    unsigned int id;
    int prop;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&prop) == 0)
        return -639;
    int value;
    char* creature = (char*)g_clientExoApp->GetCreatureById(id);
    value = 0;
    if (creature != 0) {
        SmartData::Attribute* a = (SmartData::Attribute*)(creature + 0x7c4);
        if (a->Get() != 0) {
            char* p = ((SmartData::Attribute*)(creature + 0x7c4))->Get();
            value = ((CreatureProperties*)(p + 0x190))->ForScript_GetCreaturePropertyType(prop);
        }
    }
    return g_pVirtualMachine->StackPushInteger(value) ? 0 : -638;
}
