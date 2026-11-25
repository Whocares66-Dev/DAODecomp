#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>

class CDataArrays {
public:
    virtual ~CDataArrays();
    void SetVector(unsigned int index, void* value);
};

__declspec(align(16)) struct Vec4f {
    float x;
    float y;
    float z;
    float w;
};

class StubBase {
public:
    void NoOp();
};



// FUNCTION: 0x006585F0
int ScriptCommand::SETEVENTLOCATION(int, int)
{
    CDataArrays* arr;
    StubBase* pos = 0;
    int idx;
    Vec4f vec;
    if (g_pVirtualMachine->StackPopEngineStructure(0, (void **)&arr) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&idx) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopEngineStructure(1, (void **)&pos) == 0)
        return -639;
    vec.x = ((Vec4f*)pos)->x;
    vec.y = ((Vec4f*)pos)->y;
    vec.z = ((Vec4f*)pos)->z;
    arr->SetVector(idx, &vec);
    if (g_pVirtualMachine->StackPushEngineStructure(0, arr) == 0)
        return -638;
    if (arr != 0)
        delete arr;
    if (pos != 0) {
        StubBase* p = pos;
        p->NoOp();
        operator delete(p);
    }
    return 0;
}
