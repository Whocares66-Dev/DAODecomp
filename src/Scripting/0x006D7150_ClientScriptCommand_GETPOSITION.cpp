#include <windows.h>
#include <xmmintrin.h>

__declspec(align(16)) struct Vec4 {
    float x, y, z, w;
};

class CVirtualMachine {
public:
    int StackPopObject(int* id);
    int StackPushVector(Vec4* v);
};

extern CVirtualMachine* g_VirtualMachine;

class GameObject {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual int vf6();
    int pad[0x44];
    Vec4 position0;
    Vec4 position1;
};

class CClientExoApp {
public:
    GameObject* GetGameObjectById(int id);
};

extern CClientExoApp* g_clientExoApp;

class ClientScriptCommand {
public:
    int GETPOSITION(int commandId, int argumentCount);
};

// FUNCTION: 0x006D7150
int ClientScriptCommand::GETPOSITION(int commandId, int argumentCount)
{
    int id;
    Vec4 v;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    if (g_VirtualMachine->StackPopObject(&id) == 0)
        return -0x27f;
    GameObject* obj = g_clientExoApp->GetGameObjectById(id);
    if (obj != 0) {
        if (obj->vf6() != 0) {
            obj = (GameObject*)obj->vf6();
            if (obj != 0) {
                if (obj->vf6() != 0) {
                    if (commandId != 0xe) {
                        if (commandId == 0x6c)
                            *(__m128*)&v = *(__m128*)&obj->position1;
                    } else
                        *(__m128*)&v = *(__m128*)&obj->position0;
                }
            }
        }
    }
    return g_VirtualMachine->StackPushVector(&v) != 0 ? 0 : -0x27e;
}
