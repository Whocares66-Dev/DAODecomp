#include <xmmintrin.h>
#include "MeleeRing.h"  // verified class header (tools/adopt.py)

// The collection header carries abbreviated versions of the shared ring types.
#define vector RingCollectionVector
#define ECDynArray RingCollectionDynArray
#define FixedArray RingCollectionFixedArray
#define Vector3 RingCollectionPosition
#define Vec4f RingCollectionVec4
#define MeleeRing RingCollectionEntry
#include "MeleeRings.h"  // verified class header (tools/adopt.py)
#undef MeleeRing
#undef Vec4f
#undef Vector3
#undef FixedArray
#undef ECDynArray
#undef vector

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
        if (index < (c->meleeRings.rings.first ? (unsigned)(r->rings.last-c->meleeRings.rings.first) : 0)) {
            MeleeRing* p = reinterpret_cast<MeleeRing*>(r->At(index));
            Vec4 tmp;
            tmp.x = p->centre.x;
            tmp.y = p->centre.y;
            tmp.z = p->centre.z;
            *(__m128*)&pos = *(__m128*)&tmp;
        }
    }
    return g_pVirtualMachine->StackPushVector((float*)&pos) != 0 ? 0 : -638;
}
