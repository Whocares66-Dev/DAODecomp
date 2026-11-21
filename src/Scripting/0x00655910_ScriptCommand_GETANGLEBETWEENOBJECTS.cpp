#include <windows.h>
#include <xmmintrin.h>

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* out);
    int StackPushFloat(float value);
};

extern CVirtualMachine* g_pVirtualMachine;

class CClientExoApp {
public:
    int GetObjectById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

__declspec(align(16)) struct Vector3 {
    float x;
    float y;
    float z;
    float w;
    static void Normalized(Vector3* out, const Vector3* v);
    static float SignedAngleBetween(void* a, void* b);
};

struct Dir3 {
    float x;
    float y;
    float z;
};

class ScriptCommand {
public:
    int GETANGLEBETWEENOBJECTS(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x00655910
int ScriptCommand::GETANGLEBETWEENOBJECTS(int, int)
{
    unsigned int a;
    unsigned int b;
    float angle;
    if (g_pVirtualMachine->StackPopObject(&a) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopObject(&b) == 0)
        return -639;
    char* p1 = (char*)g_clientExoApp->GetObjectById(a);
    char* p2 = (char*)g_clientExoApp->GetObjectById(b);
    angle = 0.0f;
    if (p1 != 0 && p2 != 0) {

        struct { Vector3 pa; Vector3 pb; Vector3 dir; } pair;

        pair.pa.x = *(float*)(p1 + 0x120);
        pair.pa.y = *(float*)(p1 + 0x124);
        pair.pa.z = *(float*)(p1 + 0x128);
        pair.pb.x = *(float*)(p2 + 0x120);
        pair.pb.y = *(float*)(p2 + 0x124);
        pair.pb.z = *(float*)(p2 + 0x128);
        *(__m128*)&pair.pb = _mm_sub_ps(*(__m128*)&pair.pa, *(__m128*)&pair.pb);
        pair.dir.x = *(float*)(p1 + 0x130);
        pair.dir.y = *(float*)(p1 + 0x134);
        pair.dir.z = *(float*)(p1 + 0x138);
        Vector3::Normalized(&pair.pa, &pair.pb);
        angle = Vector3::SignedAngleBetween(&pair.dir, &pair.pa) + 180.0;
    }
    return g_pVirtualMachine->StackPushFloat(angle) ? 0 : -638;
}


