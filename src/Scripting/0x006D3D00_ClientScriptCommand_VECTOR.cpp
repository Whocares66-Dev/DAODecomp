#include <windows.h>

struct Vec3 {
    float x;
    float y;
    float z;
};

class CVirtualMachine {
public:
    int StackPopFloat(float* out);
    int StackPushVector(float* v);
};

extern CVirtualMachine* g_VirtualMachine;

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
    int VECTOR(int id, int nArgs);
private:
    int unk04[4];
    int unk14;
};

// FUNCTION: 0x006D3D00
int ClientScriptCommand::VECTOR(int id, int nArgs)
{
    __declspec(align(16)) Vec3 v;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    if (g_VirtualMachine->StackPopFloat(&v.x) != 0) {
        if (g_VirtualMachine->StackPopFloat(&v.y) != 0) {
            if (g_VirtualMachine->StackPopFloat(&v.z) != 0)
                return g_VirtualMachine->StackPushVector((float*)&v) != 0 ? 0 : -0x27e;
        }
    }
    return -0x27f;
}
