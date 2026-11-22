#include <xmmintrin.h>
struct Vector3;
namespace Math { struct Vector4f; }

// Supplement the partial CDataArrays interface in this TU. These nonvirtual
// accessors add no storage or vtable entries; keep GetFlag itself unchanged.
#define GetFlag(indexDecl) GetFlag(indexDecl); \
    Vector3 *GetVector(unsigned int index); \
    float GetFloat(unsigned int index); \
    int GetInteger(unsigned int index); \
    void SetVector(unsigned int index, Math::Vector4f *value); \
    void SetFloat(unsigned int index, float value)
#include "SubAction.h"
#undef GetFlag

class Combat;
class CCCreature;
class CCArea;
class CDataArrays;
class CCCreatureStats;

struct Vector3 {
    float x, y, z, w;
};

namespace Math {
struct __declspec(align(16)) Vector4f {
    float x, y, z, w;
};
}

namespace SubActions {
    int WithinBand(const Math::Vector4f* a, const Math::Vector4f* b, float p3, float p4);
}

class Combat {
public:
    static bool __cdecl LineOfSightToPoint(Combat *obj, float *point, unsigned int ignoreId);
};

class CCArea {
public:
    float GroundHeight(void* pos, void* found, void* outPoint);
};

class CCObject {
public:
    CCArea *Area();
};

class CCCreatureStats {
public:
    void CheckModalAbilities(char autoCancel, unsigned int ability, char shapechange);
};

namespace SmartData { class Attribute {
public:
    CCCreatureStats *Get();
}; }

class CCCreature : public CCObject {
public:
    char pad0[0x120];
    float x120;
    float x124;
    float x128;
    char pad1[0x7c4 - 0x12c];
    SmartData::Attribute stats;
};

class ICreatureSource {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual CCCreature *GetCreature();
};

class CSSubActionHandler {
public:
    bool HasCreatureAndSubAction(void *creature, void *subAction);
    static bool __stdcall HasData(int data, int creature);
    void ClampRangeFloats(void *data);
    void SetWeaponState(void *creatureP, int mode, unsigned char overlay);
    bool SetApproachGoal(CCCreature *creature, CDataArrays *arrays, void *param3);
    int MoveUpdate(CCCreature *creature, CDataArrays *arrays, float f, int n);
    int MoveToLocation(void *subAction, void *owner);
};

// callee body (matched elsewhere): 0x007A2240
bool CSSubActionHandler::HasCreatureAndSubAction(void *creature, void *subAction)
{
    if (creature == 0)
        return false;
    return subAction != 0 ? true : false;
}

// callee body (matched elsewhere): 0x007A2260
bool __stdcall CSSubActionHandler::HasData(int data, int creature)
{
    return data ? true : false;
}

// FUNCTION: 0x007A99B0
int CSSubActionHandler::MoveToLocation(void *subAction, void *owner)
{
    float dist;
    CCArea *area;
    double d0;
    int mode;
    Math::Vector4f pos;
    ICreatureSource *src = (ICreatureSource *)owner;
    CCCreature *creature = src->GetCreature();
    if (!HasCreatureAndSubAction(creature, subAction)) {
        return -3;
    }
    CDataArrays *arrays = static_cast<SubAction *>(subAction)->data;
    if (!HasData((int)arrays, (int)creature)) {
        return -3;
    }
    area = creature->Area();
    if (area == 0) {
        return -3;
    }
    if (arrays->GetFlag(0) == 0) {
        Vector3 g;
        pos.x = creature->x120;
        pos.y = creature->x124;
        pos.z = creature->x128;
        arrays->SetVector(2, (Math::Vector4f *)&pos);

        Vector3 *gv = arrays->GetVector(0);
        g.x = gv->x;
        g.y = gv->y;
        g.z = gv->z;
        g.z = area->GroundHeight(&g, 0, 0);
        arrays->SetVector(0, (Math::Vector4f *)&g);
        arrays->SetVector(1, (Math::Vector4f *)&g);
        ClampRangeFloats(arrays);

        d0 = arrays->GetFloat(0);
        double diff = d0 - arrays->GetFloat(1);
        dist = 0.0 > diff ? 0.0 : (arrays->GetFloat(0) - arrays->GetFloat(1));
        arrays->SetFloat(2, dist);
        mode = arrays->GetInteger(2);

        int los = 1;
        if (arrays->GetFlag(7) != 0) {
            los = Combat::LineOfSightToPoint((Combat *)creature, (float *)&g, 0xffffffff);
        }

        char cVar2 = SubActions::WithinBand((const Math::Vector4f *)&pos, (const Math::Vector4f *)arrays->GetVector(0), arrays->GetFloat(0), arrays->GetFloat(1));
        if (cVar2 != 0 && los != 0) {
            return 1;
        }

        SetWeaponState(creature, mode, 1);
        creature->stats.Get()->CheckModalAbilities(1, 0, 0);
        SetApproachGoal(creature, arrays, area);
    }
    return MoveUpdate(creature, arrays, 0.05f, 7);
}
