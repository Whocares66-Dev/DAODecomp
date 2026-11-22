#include <windows.h>
#include <xmmintrin.h>
#include "CScriptLocation.h"  // verified class header (tools/adopt.py)

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* id);
    int StackPopVector(float* v);
    int StackPopFloat(float* f);
    int StackPushEngineStructure(int a, void* p);
};

class Stub {
public:
    int value;
    void NoOp();
};

void* operator new(unsigned int size);
void operator delete(void* p);

// The verified header omits the static Vector3::FromAngle declaration.
extern "C" void __cdecl FUN_004EAE30(float* out, float angle);
#pragma comment(linker, "/alternatename:_FUN_004EAE30=?FromAngle@Vector3@@SAXPAMM@Z")

__declspec(align(16)) struct Vec4 {
    float x;
    float y;
    float z;
    float w;
};


extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int SETLOCATION(int, int);
    int LOCATION(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x0065ACE0
int ScriptCommand::LOCATION(int, int)
{
    unsigned int objId;
    Vec4 pos;
    float angle;
    Vec4 dir;

    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    if (g_pVirtualMachine->StackPopObject(&objId) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopVector(&pos.x) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopFloat(&angle) == 0)
        return -639;
    CScriptLocation* p = new CScriptLocation;
    p->area = objId;
    *(__m128*)&p->position = *(__m128*)&pos;
    FUN_004EAE30(&dir.x, angle);
    dir.y = dir.y * -1.0;
    *(__m128*)&p->orientation = *(__m128*)&dir;
    if (g_pVirtualMachine->StackPushEngineStructure(1, p) == 0)
        return -638;
    ((Stub*)p)->NoOp();
    operator delete(p);
    return 0;
}

