#include "CVirtualMachine.h"
#include <windows.h>
#include <xmmintrin.h>

__declspec(align(16)) struct Vec4 {
    float x, y, z, w;
};

class EngineStructure {
public:
    int pad0[4];
    float x;
    float y;
    float z;
    ~EngineStructure();
};

class ScriptCommand {
public:
    int GETORIENTATIONFROMLOCATION(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x0065B7B0
int ScriptCommand::GETORIENTATIONFROMLOCATION(int, int)
{
    Vec4 v;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    EngineStructure* p = 0;
    if (g_pVirtualMachine->StackPopEngineStructure(1, (void **)&p) == 0)
        return -639;
    Vec4 t;
    t.x = p->x;
    t.y = p->y;
    t.z = p->z;
    *(__m128*)&v = *(__m128*)&t;
    if (g_pVirtualMachine->StackPushVector((float *)&v) == 0)
        return -638;
    if (p)
        delete p;
    return 0;
}
