#include <xmmintrin.h>
#include <intrin.h>

namespace SmartData
{
class Attribute
{
    int unk0[5];
};
} // namespace SmartData
class CCCreature;
class CCArea;

struct __declspec(align(16)) Vector3
{
    float x, y, z, w;
    static Vector3 Normalized(const Vector3 *v);
    static float *UnitZ();
};

class CCCombatData
{
  public:
    float RangedSightOffset(SmartData::Attribute *equipment);
};

class CCPlaceable
{
  public:
    bool HasLosMask();
};

class CCArea
{
  public:
    bool LineOfSightRaised(Vector3 *from, Vector3 *to, unsigned int ignoreId, float fromRaise, float toRaise,
                           unsigned int flags);
};

class CCObject
{
  public:
    virtual void vfn0();
    virtual void vfn1();
    virtual void vfn2();
    virtual void vfn3();
    virtual CCCreature *AsCreature();
    virtual void vfn5();
    virtual void vfn6();
    virtual void vfn7();
    virtual void vfn8();
    virtual CCPlaceable *AsPlaceable();
    virtual void vfn10();
    virtual void vfn11();
    virtual void vfn12();
    virtual void vfn13();
    virtual void vfn14();
    virtual void vfn15();
    virtual void vfn16();
    virtual void vfn17();
    virtual void vfn18();
    virtual void vfn19();
    virtual void vfn20();
    virtual void vfn21();
    virtual void vfn22();
    virtual void vfn23();
    virtual void vfn24();
    virtual void vfn25();
    virtual void vfn26();
    virtual void vfn27();
    virtual void vfn28();
    virtual Vector3 *GetStrikePoint(Vector3 *out, const Vector3 *from);
    virtual void vfn30();
    virtual void vfn31();
    virtual void vfn32();
    virtual void vfn33();
    virtual void vfn34();
    virtual void vfn35();
    virtual void vfn36();
    virtual void vfn37();
    virtual void vfn38();
    virtual void vfn39();
    virtual CCArea *GetArea();
    virtual void vfn41();
    virtual void vfn42();
    virtual void vfn43();
    virtual void vfn44();
    virtual void vfn45();
    virtual void vfn46();
    virtual void vfn47();
    virtual void vfn48();
    virtual void vfn49();
    virtual void vfn50();
    virtual void vfn51();
    virtual void vfn52();
    virtual void vfn53();
    virtual void vfn54();
    virtual void vfn55();
    virtual void vfn56();
    virtual void vfn57();
    virtual void vfn58();
    virtual void vfn59();
    virtual void vfn60();
    virtual void vfn61();
    virtual void vfn62();
    virtual void vfn63();
    virtual void vfn64();
    virtual void vfn65();
    virtual void vfn66();
    virtual void vfn67();
    virtual void vfn68();
    virtual void vfn69();
    virtual void vfn70();
    virtual void vfn71();
    virtual void vfn72();
    virtual void vfn73();
    virtual void vfn74();
    virtual void vfn75();
    virtual void vfn76();
    virtual void vfn77();
    virtual void vfn78();
    virtual void vfn79();
    virtual void vfn80();
    virtual void vfn81();
    virtual void vfn82();
    virtual void vfn83();
    virtual void vfn84();
    virtual void vfn85();
    virtual void vfn86();
    virtual void vfn87();
    virtual void vfn88();
    virtual void vfn89();
    virtual void vfn90();
    virtual void vfn91();
    virtual void vfn92();
    virtual void vfn93();
    virtual void vfn94();
    virtual void vfn95();
    virtual void vfn96();
    virtual void vfn97();
    virtual void vfn98();
    virtual void vfn99();
    virtual void vfn100();
    virtual void vfn101();
    virtual void vfn102();
    virtual void vfn103();
    virtual void vfn104();
    virtual void vfn105();
    virtual void vfn106();
    virtual void vfn107();
    virtual float GetHeight(int raised);
    char pad10[0x110];
    Vector3 position;
};

class CCCreature : public CCObject
{
  public:
    char pad130[0xbe0 - 0x130];
    SmartData::Attribute equipment;
    char padBF4[0xc60 - 0xbf4];
    CCCombatData *combatData;
};

namespace Combat
{
bool LineOfSight(CCObject *source, CCObject *target, unsigned int ignoreId, const Vector3 *from);
}

static __forceinline Vector3 *MakeSideVector(Vector3 &dir, Vector3 &fwd)
{
    // Construct the forward vector in the storage reserved for the normalized
    // side vector.
    fwd.Vector3::Vector3(Vector3::Normalized(&dir));
    float *u = Vector3::UnitZ();
    dir.x = fwd.y * u[2] - fwd.z * u[1];
    dir.y = fwd.z * u[0] - fwd.x * u[2];
    dir.z = fwd.x * u[1] - fwd.y * u[0];
    return &dir;
}

#pragma intrinsic(_ReadWriteBarrier)
namespace Combat
{
int __stdcall MergeAttackResults(int a, int b);
}

// From src/Game/0x0067C750_Combat_LineOfSight.cpp
// FUNCTION: 0x0067C750
bool Combat::LineOfSight(CCObject *source, CCObject *target, unsigned int ignoreId, const Vector3 *from)
{
    CCArea *area = source->GetArea();
    if (area)
    {
        Vector3 dir, p;
        if (from)
        {
            *(__m128 *)&p = *(const __m128 *)from;
        }
        else
        {
            *(__m128 *)&p = *(__m128 *)&source->position;
            CCCreature *creature = source->AsCreature();
            if (creature)
            {
                *(__m128 *)&dir = _mm_sub_ps(*(__m128 *)&target->position, *(__m128 *)&source->position);
                Vector3 n = Vector3::Normalized(MakeSideVector(dir, n));
                CCCombatData *data = creature->combatData;
                SmartData::Attribute *equipment = &creature->equipment;
                float off = data->RangedSightOffset(equipment);
                dir.x = n.x * off;
                dir.y = n.y * off;
                dir.z = off * n.z;
                *(__m128 *)&p = _mm_add_ps(*(__m128 *)&dir, *(__m128 *)&p);
            }
        }

        if (target->AsCreature())
        {
            return area->LineOfSightRaised(&p, &target->position, ignoreId, source->GetHeight(1), target->GetHeight(1),
                                           0x24);
        }
        CCPlaceable *placeable = target->AsPlaceable();
        unsigned int flags = 4;
        if (placeable && placeable->HasLosMask())
            flags = 0x24;
        return area->LineOfSightRaised(&p, target->GetStrikePoint(&dir, &p), ignoreId, source->GetHeight(1), 0.0f,
                                       flags);
    }
    return false;
}

// From src/Game/0x0069F530_Combat_MergeAttackResults.cpp
// FUNCTION: 0x0069F530
int __stdcall Combat::MergeAttackResults(int a, int b)
{
    int r = 0;
    if (a == 2)
        a = 1;
    if (b == 2)
        b = 1;
    else if (b == 0)
        r = a;
    if (b != 0)
    {
        if (a == 0)
            r = b;
        else
        {
            if (a == 1)
            {
                if (b == 1 || b == 3)
                    r = 1;
                else
                    _ReadWriteBarrier();
            }
            else if (a == 3)
            {
                if (b == 1)
                    r = 1;
                else if (b == 3)
                    r = a;
            }
            else if (a == 4)
                r = 1;
        }
    }
    return r;
}
