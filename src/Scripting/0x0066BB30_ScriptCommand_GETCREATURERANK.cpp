#include <windows.h>

class SmartData {
public:
    class Attribute {
    public:
        int Get();
    };
};

class CreatureStub;

class CClientExoApp {
public:
    CreatureStub* GetCreatureById(unsigned int id);
};

class CVirtualMachine {
public:
    int StackPopObject(int* out);
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int GETCREATURERANK(int, int);
};

// FUNCTION: 0x0066BB30
int ScriptCommand::GETCREATURERANK(int, int)
{
    int id = -1;
    int rank = 0;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    CreatureStub* creature = g_clientExoApp->GetCreatureById(id);
    if (creature != 0) {
        SmartData::Attribute* attr = (SmartData::Attribute*)((char*)creature + 0x4b0);
        rank = attr->Get();
    }
    return g_pVirtualMachine->StackPushInteger(rank) != 0 ? 0 : -638;
}
