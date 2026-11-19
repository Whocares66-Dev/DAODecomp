#include <windows.h>
#include <xmmintrin.h>

struct StackObj {
    int pad[1];
};

__declspec(align(16)) struct Vec3Slot {
    float x;
    float y;
    float z;
    float w;
};

class CVirtualMachine {
public:
    int StackPopObject(int* out);
    int StackPopEngineStructure(int a, float** out);
};

extern CVirtualMachine* g_pVirtualMachine;

class CClientExoApp {
public:
    char pad0[0xcd0];
    int GetCreatureById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class Stub {
public:
    void NoOp();
};

void operator_delete(void* p);

class ScriptCommand {
public:
    int SETROAMLOCATION(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x00666A10
int ScriptCommand::SETROAMLOCATION(int, int)
{
    int objectId;
    float* data;
    Vec3Slot v;
    if (g_pVirtualMachine->StackPopObject(&objectId) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopEngineStructure(1, &data) == 0)
        return -639;
    int creature = g_clientExoApp->GetCreatureById(objectId);
    if (creature != 0) {
        v.x = data[0];
        v.y = data[1];
        v.z = data[2];
        *(__m128*)(creature + 0xcd0) = *(__m128*)&v;
    }
    if (data != 0) {
        Stub* p = (Stub*)data;
        p->NoOp();
        operator_delete(p);
    }
    return 0;
}
