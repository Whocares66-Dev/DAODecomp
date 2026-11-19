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

extern CVirtualMachine* g_pVirtualMachine;

class GameObject {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual int vf6();
    int pad[0x41];
    Vec4 position;
};

class CClientExoApp {
public:
    GameObject* GetGameObjectById(int id);
};

extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int GETPOSITION(int, int);
};

// FUNCTION: 0x00655400
int ScriptCommand::GETPOSITION(int, int)
{
    float idf;
    Vec4 v;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    if (g_pVirtualMachine->StackPopObject((int*)&idf) == 0)
        return -639;
    GameObject* obj = g_clientExoApp->GetGameObjectById(*(int*)&idf);
    if (obj != 0) {
        if (obj->vf6() != 0) {
            obj = (GameObject*)obj->vf6();
            if (obj != 0) {
                if (obj->vf6() != 0) {
                    *(__m128*)&v = *(__m128*)&obj->position;
                }
            }
        }
    }
    return g_pVirtualMachine->StackPushVector(&v) != 0 ? 0 : -638;
}
