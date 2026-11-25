#include "ClientScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>
#include <xmmintrin.h>

struct __declspec(align(16)) Vector3 {
    float x, y, z, w;
    static float Magnitude(const Vector3& v);
};

class CClientExoApp {
public:
    int GetObjectById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;



// FUNCTION: 0x006D3F60
int ClientScriptCommand::GETDISTANCEBETWEENOBJECTS(int id, int nArgs)
{
    float dist = -1.0f;
    int id1;
    if (g_VirtualMachine->StackPopObject(&id1) == 0)
        return -0x27f;
    int id2;
    if (g_VirtualMachine->StackPopObject(&id2) == 0)
        return -0x27f;
    int o1 = g_clientExoApp->GetObjectById(id1);
    int o2 = g_clientExoApp->GetObjectById(id2);
    if (o1 != 0 && o2 != 0) {
        Vector3 diff;
        *(__m128*)&diff = _mm_sub_ps(*(__m128*)((char*)o1 + 0x120), *(__m128*)((char*)o2 + 0x120));
        dist = Vector3::Magnitude(diff);
    }
    return g_VirtualMachine->StackPushFloat(dist) ? 0 : -0x27e;
}
