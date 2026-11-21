#include <windows.h>
#include <xmmintrin.h>

struct Vector3 { float x, y, z; };
struct MeleeRing { Vector3 centre; };

struct MeleeRings {
    int unk0;
    MeleeRing** begin;
    MeleeRing** end;
    MeleeRing* At(unsigned int index);
};

class CCCreature {
public:
    int pad[0x2d1];
    MeleeRings meleeRings;
};

class CClientExoApp {
public:
    CCCreature* GetCreatureById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* value);
    int StackPopInteger(unsigned int* value);
    int StackPushVector(float* v);
};

extern CVirtualMachine* g_pVirtualMachine;

__declspec(align(16)) struct Vec4 {
    float x;
    float y;
    float z;
    float w;
};

class ScriptCommand {
public:
    int GETMELEERINGPOSITION(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x0066CAC0
int ScriptCommand::GETMELEERINGPOSITION(int, int)
{
    unsigned int objectId = 0xffffffff;
    if (g_pVirtualMachine->StackPopObject(&objectId) == 0)
        return -639;
    unsigned int index = 0;
    if (g_pVirtualMachine->StackPopInteger(&index) == 0)
        return -639;
    Vec4 pos;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    CCCreature* c = g_clientExoApp->GetCreatureById(objectId);
    if (c != 0) {
        MeleeRings* r = &c->meleeRings;
        if (index < (c->meleeRings.begin ? (unsigned)(r->end-c->meleeRings.begin) : 0)) {
            MeleeRing* p = r->At(index);
            Vec4 tmp;
            tmp.x = p->centre.x;
            tmp.y = p->centre.y;
            tmp.z = p->centre.z;
            *(__m128*)&pos = *(__m128*)&tmp;
        }
    }
    return g_pVirtualMachine->StackPushVector((float*)&pos) != 0 ? 0 : -638;
}
