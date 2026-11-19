#include <windows.h>

namespace SmartData {
class Attribute {
public:
    void* Get();
};
}

class CCCreatureStats {
public:
    void SetBase(unsigned int id, float value, int flag);
    void SetCurrent(unsigned int id, float value, int flag);
    void SetModifier(unsigned int id, float value, int flag);
};

class CClientExoApp {
public:
    void* GetCreatureById(unsigned int id);
};

class CVirtualMachine {
public:
    int StackPopObject(int* value);
    int StackPopInteger(int* value);
    int StackPopFloat(float* value);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int SETCREATUREPROPERTY(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x00669890
int ScriptCommand::SETCREATUREPROPERTY(int, int)
{
    int objId;
    if (g_pVirtualMachine->StackPopObject(&objId) == 0)
        return -639;
    int value;
    if (g_pVirtualMachine->StackPopInteger(&value) == 0)
        return -639;
    float f;
    if (g_pVirtualMachine->StackPopFloat(&f) == 0)
        return -639;
    int flag = 1;
    if (g_pVirtualMachine->StackPopInteger(&flag) == 0)
        return -639;
    char* creature = (char*)g_clientExoApp->GetCreatureById(objId);
    if (creature == 0)
        return 0;
    SmartData::Attribute* attr = (SmartData::Attribute*)(creature + 0x7c4);
    if (attr->Get() == 0)
        return 0;
    switch (flag)
    {
    case 1:
    case 2:
        ((CCCreatureStats*)attr->Get())->SetBase(value, f, 1);
        return 0;
    case 3:
        ((CCCreatureStats*)attr->Get())->SetCurrent(value, f, 1);
        return 0;
    case 4:
        ((CCCreatureStats*)attr->Get())->SetModifier(value, f, 1);
        return 0;
    }
    return 0;
}
