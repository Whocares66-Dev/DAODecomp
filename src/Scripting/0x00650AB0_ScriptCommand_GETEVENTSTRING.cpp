#include <windows.h>
#include "ECBase/ECString.h"



class CDataArrays {
public:
    virtual ~CDataArrays();
    ECBase::ECString* GetString(unsigned int index);
};

class CVirtualMachine {
public:
    int StackPopEngineStructure(int a, CDataArrays** out);
    int StackPopInteger(int* value);
    int StackPushString(ECBase::ECString* s);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int GETEVENTSTRING(int, int);
};

// FUNCTION: 0x00650AB0
int ScriptCommand::GETEVENTSTRING(int, int)
{
    ECBase::ECString s;
    CDataArrays* arr;
    int idx;
    if (g_pVirtualMachine->StackPopEngineStructure(0, &arr) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&idx) == 0)
        return -639;
    s = *arr->GetString(idx);
    if (g_pVirtualMachine->StackPushString(&s) == 0)
        return -638;
    delete arr;
    return 0;
}
