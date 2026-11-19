#include <windows.h>
#include <xmmintrin.h>

struct __declspec(align(16)) Vector3 {
    float x, y, z, w;
    static float Magnitude(const Vector3& v);
};

class CVirtualMachine {
public:
    int StackPopObject(void* out);
    int StackPushFloat(float value);
};

extern CVirtualMachine* g_VirtualMachine;

class CClientExoApp {
public:
    int GetObjectById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class ClientScriptCommand {
public:
    virtual void vslot00();
    virtual void vslot04();
    virtual void vslot08();
    virtual void vslot0C();
    virtual void vslot10();
    virtual void vslot14();
    virtual void vslot18();
    virtual void vslot1C();
    virtual void vslot20();
    virtual void vslot24();
    virtual void vslot28();
    virtual void vslot2C();
    virtual void vslot30();
    virtual void vslot34();
    virtual void vslot38();
    virtual void unk3C(int value);
    int GETDISTANCEBETWEENOBJECTS(int id, int nArgs);
};

// FUNCTION: 0x006D3F60
int ClientScriptCommand::GETDISTANCEBETWEENOBJECTS(int id, int nArgs)
{
    float dist = -1.0f;
    unsigned int id1;
    if (g_VirtualMachine->StackPopObject(&id1) == 0)
        return -0x27f;
    unsigned int id2;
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
