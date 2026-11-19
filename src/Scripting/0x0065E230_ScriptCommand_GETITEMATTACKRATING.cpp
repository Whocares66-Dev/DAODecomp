#include <windows.h>

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* value);
    int StackPushFloat(float value);
};

class CClientExoApp {
public:
    void* GetItemById(unsigned int id);
};

class CRules {
public:
    bool GetFloat(unsigned int table, unsigned int row, unsigned int column, float* out);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;
extern CRules* g_rules;

class ScriptCommand {
public:
    int GETITEMATTACKRATING(int, int);
};

// FUNCTION: 0x0065E230
int ScriptCommand::GETITEMATTACKRATING(int, int)
{
    unsigned int id = 0xffffffff;
    float value = 0.0f;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    void* item = g_clientExoApp->GetItemById(id);
    if (item != 0)
        g_rules->GetFloat(6, *(unsigned short*)((char*)item + 0x464), 0xa2ce7725, &value);
    int r = g_pVirtualMachine->StackPushFloat(value);
    return r != 0 ? 0 : -638;
}
