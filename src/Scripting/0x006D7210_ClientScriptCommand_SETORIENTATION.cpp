#include <windows.h>
#include <xmmintrin.h>

class CVirtualMachine {
public:
    int StackPopObject(int* obj);
    int StackPopInteger(int* v);
    int StackPopVector(float* v);
};

class CCArea;
class MovementPath;

class CCObject {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual CCObject* vf10();
    virtual void vf14();
    virtual CCObject* vf18();
    void SetOrientation(const __m128* v);
    void SetPosition(const void* position, bool force);
    CCArea* Area();
    char pad[0x10];
    unsigned char type;
};

class CCCreature : public CCObject {
public:
    MovementPath* Movement();
};

class CCArea {
public:
    int GetSafeLocation(void* position, float maxRadius, void* path, int reachable, void* out, bool snap, int creatureCheck, float minRadius);
};

class CClientExoApp {
public:
    CCObject* GetGameObjectById(int id);
};

__declspec(align(16)) struct Vector3 {
    float x, y, z, w;
    static Vector3* Normalized(Vector3* out, const Vector3* v);
};

extern CVirtualMachine* g_VirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ClientScriptCommand {
public:
    int SETORIENTATION(int commandId, int argumentCount);
};

// FUNCTION: 0x006D7210
int ClientScriptCommand::SETORIENTATION(int commandId, int argumentCount)
{
    int obj;
    Vector3 v;
    Vector3 tmp;
    Vector3 outPos;
    int reachable = 1;
    outPos.x = 0.0f;
    outPos.y = 0.0f;
    outPos.z = 0.0f;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    if (g_VirtualMachine->StackPopObject(&obj) == 0)
        return -0x27f;
    if (g_VirtualMachine->StackPopVector(&v.x) == 0)
        return -0x27f;
    if (commandId == 0x6d) {
        if (g_VirtualMachine->StackPopInteger(&reachable) == 0)
            return -0x27f;
    }
    CCObject* o = g_clientExoApp->GetGameObjectById(obj);
    if (o != 0) {
        if (o->vf18() != 0) {
            CCObject* p = o->vf18();
            if (p != 0) {
                if (p->vf18() != 0) {
                    switch (commandId) {
                    case 0x6b:
                        *(__m128*)&v = *(__m128*)Vector3::Normalized(&tmp, &v);
                        p->SetOrientation((const __m128*)&v);
                        break;
                    case 0x6d:
                        if (reachable == 0 || p->type != 6) {
                            p->SetPosition(&v, false);
                            return 0;
                        }
                        {
                            CCCreature* c = (CCCreature*)p->vf10();
                            CCArea* area = p->Area();
                            if (area != 0 && c != 0) {
                                float minRadius = 0.0f;
                                int ok = area->GetSafeLocation(&v, 5.0f, c->Movement(), 1, &outPos, true, 0, minRadius);
                                if (ok == 1) {
                                    c->SetPosition(&outPos, false);
                                    return 0;
                                }
                            }
                        }
                        break;
                    }
                }
            }
        }
    }
    return 0;
}
