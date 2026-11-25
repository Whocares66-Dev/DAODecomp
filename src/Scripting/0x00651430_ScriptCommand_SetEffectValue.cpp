#include "ECBase/ECString.h"
#include "CVirtualMachine.h"
#include <windows.h>



class CDataArrays {
public:
    virtual ~CDataArrays();
    void SetInteger(int id, int value);
    void SetFloat(int id, float value);
    void SetObject(int id, int value);
    void SetString(int id, ECBase::ECString* value);
};

class ScriptCommand {
public:
    int SetEffectValue(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x00651430
int ScriptCommand::SetEffectValue(int param, int)
{
    CDataArrays* arr = 0;
    int id;
    union {
        int i;
        float f;
    } value;
    if (g_pVirtualMachine->StackPopEngineStructure(3, (void **)&arr) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&id) == 0)
        return -639;
    if (param == 0x2ac) {
        if (g_pVirtualMachine->StackPopInteger(&value.i) == 0)
            return -639;
        if (arr != 0)
            arr->SetInteger(id, value.i);
    } else if (param == 0x2ae) {
        if (g_pVirtualMachine->StackPopFloat(&value.f) == 0)
            return -639;
        if (arr != 0)
            arr->SetFloat(id, value.f);
    } else if (param == 0x2b0) {
        if (g_pVirtualMachine->StackPopObject(&value.i) == 0)
            return -639;
        if (arr != 0)
            arr->SetObject(id, value.i);
    } else if (param == 0x2b2) {
        ECBase::ECString s;
        if (g_pVirtualMachine->StackPopString(&s) == 0)
            return -639;
        if (arr != 0)
            arr->SetString(id, &s);
    }
    if (g_pVirtualMachine->StackPushEngineStructure(3, arr) == 0)
        return -638;
    if (arr != 0)
        delete arr;
    return 0;
}
