#include <windows.h>
#include <xmmintrin.h>

class CVirtualMachine {
public:
    int StackPopObject(int* obj);
    int StackPopVector(float* v);
};

class CCObject {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual CCObject* vf18();
    void SetOrientation(const __m128* v);
};

class CClientExoApp {
public:
    CCObject* GetGameObjectById(int id);
};

__declspec(align(16)) struct Vector3 {
    float x, y, z, w;
    static Vector3* Normalized(Vector3* out, const Vector3* v);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int SETORIENTATION(int, int);
};

// FUNCTION: 0x00655340
int ScriptCommand::SETORIENTATION(int, int)
{
    int obj;
    Vector3 v;
    Vector3 tmp;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopVector(&v.x) == 0)
        return -639;
    CCObject* o = g_clientExoApp->GetGameObjectById(obj);
    if (o != 0) {
        if (o->vf18() != 0) {
            CCObject* p = o->vf18();
            if (p != 0) {
                if (p->vf18() != 0) {
                    *(__m128*)&v = *(__m128*)Vector3::Normalized(&tmp, &v);
                    p->SetOrientation((const __m128*)&v);
                }
            }
        }
    }
    return 0;
}
