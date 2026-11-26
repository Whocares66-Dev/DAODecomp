#include <xmmintrin.h>
#include <intrin.h>
#include <vector>
#include <algorithm>
#include "ECBase/ECDynArray.h"

class CCArea;
class MovementPath;

__declspec(align(16)) struct Vector3 {
    float x, y, z, w;
    static Vector3* Normalized(Vector3* out, const Vector3* v);
};

class CCArea {
public:
    int GetSafeLocation(void* position, float maxRadius, void* path, int reachable, void* out, bool snap, int creatureCheck, float minRadius);
};

class CCCreature;
class Vec4f;
class CResGFF;
class CCObject {
public:
    virtual ~CCObject(); 
    virtual void SetId(unsigned int id); 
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
    virtual void * GetItemContainer(); 
    virtual void vf38(); 
    virtual void * AsEffectsHolder(); 
    virtual void vf40(); 
    virtual void vf44(); 
    virtual void vf48(); 
    virtual void vf4C(); 
    virtual void vf50(); 
    virtual void SaveToStruct(void*saveBlock); 
    virtual unsigned char LoadPlacementFromStruct(void*gff4Struct, int b); 
    virtual bool ReadFields(void* a1, void* a2, void* a3); 
    virtual void GetDebugString(void*outString); 
    virtual void vf64(); 
    virtual void vf68(); 
    virtual void vf6C(); 
    virtual void vf70(); 
    virtual void GetStrikePoint(float *out, int unused); 
    virtual void SetFacingAngle(float angle); 
    virtual void OnPositionChanged(int a1, int a2); 
    virtual void OnOrientationChanged(); 
    virtual int InMeleeReach(CCCreature *other, Vec4f *param_2); 
    virtual void LoadFromStruct(void*gff4Struct); 
    virtual void RemoveVisualEffects(); 
    virtual void vf90(); 
    virtual bool ShouldShowInteractiveEffect(); 
    virtual unsigned char MeleeRingSpot(int a, float *out, int c, int d, int e); 
    virtual float PersonalSpace();
    CCArea* Area();
};

class CCCreature : public CCObject {
public:
    virtual float PersonalSpace();

    char pad0[0x120 - 4];
    __m128 position;  // 0x120
    int pad130[(0xA40 - 0x130)/4];
    MovementPath* movementPath; // 0xA40

    bool CanBePushedAside();
    MovementPath* Movement();
    int QueueMoveToLocation(void* pos, int run, float f, int a, int b, int c, int d, int e, int g, int h, int i);
    bool PushAside(CCCreature* other, Vector3* dir);
};

MovementPath* CCCreature::Movement() { return movementPath; }

namespace SmartData {
struct NoMemberLookup;
struct InternalStorage;
struct ObserverNotification;
template<class T, class Lookup, class Storage, class Notification>
struct Attribute {
    int unk0, unk4, unk8, unkC;
    bool operator==(const Attribute&) const;
};
}
typedef SmartData::Attribute<short, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AbilityHeader;
class MinimizedAbilityHeaderList : public std::vector<AbilityHeader> {
public:
    int IndexOf(AbilityHeader* entry);
};

class CCItem {
public:
    int pad0[0x6EC / 4];
    ECBase::ECDynArray<unsigned int> reservations;
    void ReleaseReservation(unsigned int creatureId);
};

// From src/Game/0x006AC0A0_CCCreature_PushAside.cpp
// FUNCTION: 0x006AC0A0
bool CCCreature::PushAside(CCCreature* other, Vector3* dir)
{
    if (other == 0)
        return false;
    if (!other->CanBePushedAside())
        return false;

    Vector3 diff, n2, target, n3;
    {
    Vector3 n1;
    __m128 dirv = *(__m128*)dir;
    _ReadWriteBarrier();
    *(__m128*)&diff = _mm_sub_ps(other->position, dirv);
    Vector3::Normalized(&n1, &diff);
    *(__m128*)&diff = _mm_sub_ps(other->position, position);
    Vector3::Normalized(&n2, &diff);
    *(__m128*)&n2 = _mm_add_ps(*(__m128*)&n1, *(__m128*)&n2);
    }
    double ps1 = PersonalSpace();
    float radius = (float)(other->PersonalSpace() + ps1);
    Vector3* nn = Vector3::Normalized(&n3, &n2);
    Vector3 prod;
    prod.x = nn->x * radius;
    prod.y = nn->y * radius;
    prod.z = nn->z * radius;
    diff.x = 0.0f;
    diff.y = 0.0f;
    diff.z = 0.0f;
    *(__m128*)&target = _mm_add_ps(*(__m128*)&prod, *(__m128*)dir);

    CCArea* area = Area();
    if (area != 0)
    {
        int ok = area->GetSafeLocation(&target, (float)(other->PersonalSpace() * 5.0), other->Movement(), 0, &diff, true, 0, 0.0f);
        if (ok != 0)
        {
            other->QueueMoveToLocation(&diff, 1, 0.0f, 0, 0, 1, 0, 1, 2, 1, 0);
            return true;
        }
    }
    return false;
}

// From src/Game/0x006AE450_MinimizedAbilityHeaderList_IndexOf.cpp
// FUNCTION: 0x006AE450
int MinimizedAbilityHeaderList::IndexOf(AbilityHeader* entry) {
    std::vector<AbilityHeader>::iterator it = std::find(begin(), end(), *entry);
    if (it == end()) return -1;
    return it - begin();
}

// From src/Game/0x006AEC10_CCItem_ReleaseReservation.cpp
// FUNCTION: 0x006AEC10
void CCItem::ReleaseReservation(unsigned int creatureId)
{
    reservations.RemoveValue(creatureId);
}
