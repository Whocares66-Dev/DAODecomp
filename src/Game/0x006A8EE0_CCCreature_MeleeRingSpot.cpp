// Candidate for 0x006A8EE0 CCCreature::MeleeRingSpot.

// The collection header carries abbreviated versions of the ring and its helpers.
#include "MeleeRing.h"  // verified class header (tools/adopt.py)
#define vector RingCollectionVector
#define ECDynArray RingCollectionDynArray
#define FixedArray RingCollectionFixedArray
#define Vector3 RingCollectionPosition
#define Vec4f RingCollectionVec4
#define MeleeRing RingCollectionEntry
// Supply the member declaration missing from the collection header.
#define At(index) At(index); unsigned char ClaimNearest(void*, unsigned int, void*, void*, float, float, unsigned char)
#include "MeleeRings.h"  // verified class header (tools/adopt.py)
#undef At
#undef MeleeRing
#undef Vec4f
#undef Vector3
#undef FixedArray
#undef ECDynArray
#undef vector

#define vector MovementPathVector
#define Vector3 MovementPathVector3
#include "MovementPath.h"  // verified class header (tools/adopt.py)
#undef Vector3
#undef vector
struct Vec4 {
    float x, y, z, w;
};

class CCCreature;

class CClientExoApp {
public:
    CCCreature* GetCreatureById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class CCCreature {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual unsigned char MeleeRingSpot(unsigned int attackerId, void* out, float space, bool claim, int flag);  // 0x98
    virtual float PersonalSpace();  // 0x9C

    int pad0[(0x120 - 4) / 4];
    Vec4 position;                  // 0x120
    int pad1[(0x254 - 0x130) / 4];
    unsigned int areaId;            // 0x254
    int pad2[(0xB44 - 0x258) / 4];
    MeleeRings meleeRings;          // 0xB44

    MovementPath* Movement();
    void PlaceObstacle();
};

// FUNCTION: 0x006A8EE0
unsigned char CCCreature::MeleeRingSpot(unsigned int attackerId, void* out, float space, bool claim, int flag)
{
    unsigned char lifted = 0;
    unsigned char result = 0;
    CCCreature* creature = g_clientExoApp->GetCreatureById(attackerId);
    if (creature != 0)
    {
        float offset = reinterpret_cast<MeleeRing*>(creature->meleeRings.At(0))->offset;
        lifted = creature->Movement()->parameters->stamped;
        if (lifted)
        {
            MovementPath* path = creature->Movement();
            path->LiftObstacle();
        }
        unsigned int area = creature->areaId;
        result = meleeRings.ClaimNearest(out, attackerId, (void*)area, &creature->position, creature->PersonalSpace(), offset, claim);
        if (lifted)
        {
            creature->PlaceObstacle();
        }
    }
    return result;
}
