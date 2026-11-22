#define _interlockedbittestandset sdk_interlockedbittestandset
#define _interlockedbittestandreset sdk_interlockedbittestandreset
#include <windows.h>
#undef _interlockedbittestandset
#undef _interlockedbittestandreset
#undef GetObject
#include <xmmintrin.h>
#include <intrin.h>
#define vector EffectsVector
#include "EffectsHolder.h"
#undef vector
// Supplement the incomplete CDataArrays interface without changing its layout.
#define GetFlag(index) GetObject(index); int GetFlag(index)
#include "SubAction.h"
#undef GetFlag
#include "ArrivalPoint.h"
#define DAO_AREA_EXTERNAL_WSTRING
#define CResRef AreaListCResRef
#define ResRef AreaListResRef
#include "CSAreaList.h"
#undef ResRef
#undef CResRef
#undef DAO_AREA_EXTERNAL_WSTRING
// Loading data stores a packed view of the arrival record.
#define ArrivalPoint LoadingArrivalPoint
#define wstring LoadingString
#define ECString LoadingECString
#include "GameModeLoadingData.h"
#undef ECString
#undef wstring
#undef ArrivalPoint

// The path and sync headers describe different partial views of these helper types.
#define Vector3 PathVector3
#define vector PathRouteVector
#include "MovementPath.h"
#undef vector
#undef Vector3
#define Vector3 SyncVector3
#define CCCreature SyncCreatureView
#define Vector4f SyncVector4f
#include "SyncAlign.h"
#undef Vector4f
#undef CCCreature
#undef Vector3

class Vector3 {
public:
    float x,y,z,w;
    static float* __cdecl UnitX();
    static float* __cdecl UnitZ();
    static void __cdecl RotateAboutAxis(void *out, void *v, void *axis, float angle);
    static void* __cdecl Scale3(void *out, const float *v, float s);
    static void* __cdecl Normalized(void *out, void *v);
};

int __cdecl RandomSymmetric(int n);
void* __cdecl operator_new(unsigned int size);


class CCArea;

class CCPlaceable {
public:
    void* GetNearestPointInList(void *out, void *pos);
    int pad0[0x120 / 4];
    Vector3 position;
};

class CCPlayer {
public:
    class CCObject* GetControlledCreature();
};

class CCModule {
public:
    int pad0[0x2cc / 4];
    class CSAreaList *areaList;
};

class CClientExoApp {
public:
    int pad0[0xd0 / 4];
    CCPlayer *player;
    class CCObject* GetObjectById(unsigned int id);
    CCModule* GetModule();
    void SetGameMode(int mode, int force, void *data);
};
extern CClientExoApp *g_clientExoApp;


class CCObject {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual class CCCreature* vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual class CCPlaceable* vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C();
    virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4C();
    virtual void vf50(); virtual void vf54(); virtual void vf58(); virtual void vf5C();
    virtual void vf60(); virtual void vf64(); virtual void vf68(); virtual void vf6C();
    virtual void vf70(); virtual void vf74(); virtual void vf78(); virtual void vf7C();
    virtual void vf80(); virtual void vf84(); virtual void vf88(); virtual void vf8C();
    virtual void vf90(); virtual void vf94(); virtual void vf98(); virtual float vf9C();
    virtual class CCArea* vfA0();

    SmartData::Attribute attr4;
    char pad8[0x14 - 0x8];
    unsigned char type;
    char pad15[0x120 - 0x15];
    Vector3 position;
    Vector3 orientation;
    class CCArea* Area();
    void SetPosition(void *position, bool force);
    void SetOrientation(const void *v);
};

class CCCreature : public CCObject {
public:
    virtual void vfA4(); virtual void vfA8(); virtual void vfAC(); virtual void vfB0();
    virtual void vfB4(); virtual void vfB8(); virtual void vfBC(); virtual void vfC0();
    virtual void vfC4(); virtual void vfC8(); virtual void vfCC(); virtual void vfD0();
    virtual void vfD4(); virtual void vfD8(); virtual void vfDC(); virtual void vfE0();
    virtual void vfE4(); virtual void vfE8(); virtual void vfEC(); virtual void vfF0();
    virtual void vfF4(); virtual void SetLocation(void *area, void *pos, int force);
    virtual void vfFC(); virtual void vf100(); virtual void vf104(); virtual void vf108();
    virtual void vf10C(); virtual void vf110(); virtual void vf114(); virtual void vf118();
    virtual void vf11C(); virtual void vf120(); virtual void vf124(); virtual void vf128();
    virtual void vf12C(); virtual void vf130(); virtual void vf134(); virtual void vf138();
    virtual void vf13C(); virtual void vf140(); virtual void vf144(); virtual void vf148();
    virtual void vf14C(); virtual void vf150(); virtual void vf154(); virtual void vf158();
    virtual void vf15C(); virtual void vf160(); virtual void vf164(); virtual void vf168();
    virtual void vf16C(); virtual void vf170(); virtual void vf174(); virtual void vf178();
    virtual void vf17C(); virtual void vf180(); virtual void vf184(); virtual void vf188();
    virtual void vf18C(); virtual void vf190(); virtual void vf194(); virtual void vf198();
    virtual void vf19C(); virtual void vf1A0(); virtual void vf1A4(); virtual void vf1A8();
    virtual void vf1AC(); virtual void vf1B0(); virtual void vf1B4(); virtual void vf1B8();
    virtual void vf1BC(); virtual void vf1C0(); virtual void vf1C4(); virtual void vf1C8();
    virtual void vf1CC(); virtual int IsDead();
    bool IsControlled();
    bool InPartyByte();
    bool PlaceInPartyFormation(CCCreature *controlled, void *arg);
    MovementPath* Movement();
    void ReattachAreasOfEffect(void *pos, int attr);
};

class CCArea {
public:
    int unk0;
    SmartData::Attribute attr4;
    char pad8[0x180-8];
    std::wstring tag;
    int GetSafeLocation(void *position, float maxRadius, void *path, int reachable,
                        void *out, bool snap, int creatureCheck, float minRadius);
};

struct Owner {
    virtual void v0();
    virtual void v4();
    virtual void v8();
    virtual void vC();
    virtual void *Get();
};


class CSSubActionHandler {
public:
    int JumpToObject(void *subAction, Owner *owner);
};

struct __declspec(align(16)) JumpVectors {
    Math::Vector4f facing, pos, outPos, d;
    Math::Vector4f scaleDefault, normalPlaceable, scaleCreature, nearest;
    Math::Vector4f normalCreature, normalDefault;
};

// FUNCTION: 0x007A3C80
int CSSubActionHandler::JumpToObject(void *subAction, Owner *owner)
{
    CCCreature *creature = (CCCreature *)owner->Get();
    CDataArrays *arrays = ((SubAction *)subAction)->data;
    CCObject *target = g_clientExoApp->GetObjectById(arrays->GetObject(0));
    if (creature != 0 && creature->IsDead() != 1 && target != 0
        && target->attr4.Get() != creature->attr4.Get()) {
        JumpVectors v;
        __m128 lhs, rhs, fv, posValue;
        void* normalOut;
        v.pos.x = 0.0f; v.pos.y = 0.0f; v.pos.z = 0.0f;
        v.facing.x = 0.0f; v.facing.y = 0.0f; v.facing.z = 0.0f;
        _ReadWriteBarrier();
        int ty = target->type;
        switch (ty) {
        default:
            rhs = *(__m128*)Vector3::Scale3(&v.scaleDefault, &target->orientation.x, creature->vf9C());
            lhs = *(__m128*)&target->position;
            normalOut = &v.normalDefault;
        _ReadWriteBarrier();
        posValue = _mm_add_ps(lhs, rhs);
        v.pos.value = posValue;
        v.d.value = _mm_sub_ps(_mm_load_ps(&target->position.x), posValue);
        fv = *(__m128*)Vector3::Normalized(normalOut, &v.d);
            goto Store;
        case 13:
            *(__m128*)&v.pos = *(__m128*)&target->position;
            fv = *(__m128*)&target->orientation;
            goto Store;
        case 10:
            {
                CCPlaceable* pl = target->vf24();
                *(__m128*)&v.pos = *(__m128*)pl->GetNearestPointInList(&v.nearest, &pl->position);
                *(__m128*)&v.d = _mm_sub_ps(*(__m128*)&pl->position, *(__m128*)&v.pos);
                void* normalized = Vector3::Normalized(&v.normalPlaceable, &v.d);
                _ReadWriteBarrier();
                fv = *(__m128*)normalized;
            }
            goto Store;
        case 6:
            {
                CCCreature* pc = target->vf10();
                if (pc && pc->IsControlled() && creature->InPartyByte()) {
                    creature->PlaceInPartyFormation(pc, &v.pos);
                    fv = *(__m128*)&creature->orientation;
                    goto Store;
                }
                float angle = (float)RandomSymmetric(0x168) * 0.017453279346227646;
                Vector3::RotateAboutAxis(&v.d, Vector3::UnitX(), Vector3::UnitZ(), angle);
                float ts = target->vf9C();
                float s = creature->vf9C() + ts;
                lhs = *(__m128*)Vector3::Scale3(&v.scaleCreature, &v.d.x, s);
                rhs = *(__m128*)&target->position;
                normalOut = &v.normalCreature;
            }
        }
        _ReadWriteBarrier();
        posValue = _mm_add_ps(lhs, rhs);
        v.pos.value = posValue;
        v.d.value = _mm_sub_ps(_mm_load_ps(&target->position.x), posValue);
        fv = *(__m128*)Vector3::Normalized(normalOut, &v.d);
    Store:
        *(__m128*)&v.facing = fv;
    Area:
        {
            CCArea *area = target->Area();
            if (area == 0)
                return -1;
            creature->Movement()->Clear();
            v.outPos.x = 0.0f;
            v.outPos.y = 0.0f;
            v.outPos.z = 0.0f;
            int ok = area->GetSafeLocation(&v.pos, 5.0f, creature->Movement(), 0, &v.outPos, true, 1, 0.0f);
            if (ok != 1)
                return -1;
            ((EffectsHolder *)((char *)creature + 0x70))->RemoveSyncEffects();
            SyncAlign *sync = (SyncAlign *)((char *)creature + 0x744);
            sync->SetRate(0.0f);
            sync->StopPartnerRate();
            if (area == creature->vfA0()) {
                creature->SetPosition(&v.outPos, false);
                creature->SetOrientation(&v.facing);
                creature->ReattachAreasOfEffect(&v.outPos, area->attr4.Get());
                return 1;
            }
            CCPlayer *player = g_clientExoApp->player;
            if (player != 0) {
                CCObject *controlled = player->GetControlledCreature();
                if (creature == controlled->vf10()) {
                    CCModule *module = g_clientExoApp->GetModule();
                    CSAreaList *areas = module->areaList;
                    if (areas != 0) {
                        int idx = areas->FindAreaIndexById(area->attr4.Get());
                        if (idx != -1) {
                            ArrivalPoint ap;
                            ap.areaTag = area->tag;
                            *(__m128 *)&ap.position = *(__m128 *)&v.outPos;
                            *(__m128 *)&ap.facing = *(__m128 *)&v.facing;
                            g_clientExoApp->SetGameMode(9, 1, new GameModeLoadingData(5, &ap));
                            return 1;
                        }
                    }
                    return -1;
                }
            }
            creature->SetLocation(area, &v.outPos, 0);
            return 1;
        }
    }
    return -3;
}

