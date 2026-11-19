#include <windows.h>

__declspec(align(16)) class Vector3 {
public:
    float x;
    float y;
    float z;
    float w;
    static void Normalized(Vector3* __restrict out, const Vector3* v);
    static float ToAngle(const Vector3& v);
};

class CVirtualMachine {
public:
    int StackPopEngineStructure(int a, int* out);
    int StackPushFloat(float value);
};

extern CVirtualMachine* g_pVirtualMachine;

namespace ECMemory { void operator_delete(void* p); }

class Stub {
public:
    void NoOp();
};

struct EngineStructure {
    char pad[0x10];
    Vector3 pos;
};

class ScriptCommand {
public:
    int GETFACINGFROMLOCATION(int, int);
};

// FUNCTION: 0x0065B630
int ScriptCommand::GETFACINGFROMLOCATION(int, int)
{
    EngineStructure* obj;
    if (g_pVirtualMachine->StackPopEngineStructure(1, (int*)&obj) == 0)
        return 0xfffffd81;
    Vector3 tmp;
    tmp.x = obj->pos.x;
    tmp.y = obj->pos.y;
    tmp.z = obj->pos.z;
    Vector3 n;
    Vector3::Normalized(&n, &tmp);
    n.y = n.y * -1.0;
    float angle = Vector3::ToAngle(n);
    if (g_pVirtualMachine->StackPushFloat(angle) == 0)
        return 0xfffffd82;
    if (obj != 0) {
        EngineStructure* p = obj;
        ((Stub*)p)->NoOp();
        ECMemory::operator_delete(p);
    }
    return 0;
}
