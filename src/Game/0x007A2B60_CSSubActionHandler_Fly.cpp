#include <math.h>
#include <xmmintrin.h>
#include <dao_x87.h>
#include <new>
// The verified clip-event header supplies its own VC8 wstring layout.
#define wstring VC8WString
#include "Pathfinding/World.h"
#undef wstring
namespace Math {
    struct Vector4f {
        union {
            __m128 value;
            struct {
                float x, y, z, w;
            };
        };
    };
}
typedef Math::Vector4f Vector4;

// SubAction's CDataArrays declaration omits the storage and accessors used here.
struct CDataArraysData {
    void* integers;
    void* floats;
    void* flags;
    void* objects;
    void* strings;
    void* vectors;
    void* quaternions;
};
#define GetFlag(index) GetFlag(index); CDataArrays(); \
    Vector3* GetVector(unsigned); void SetVector(unsigned, Math::Vector4f*); \
    void SetInteger(unsigned, int); void SetFloat(unsigned, float); \
    CDataArraysData CDataArrays_data
#include "SubAction.h"
#undef GetFlag
class AnimBase {
public:
    class ClipEventsEntry;
    ClipEventsEntry* FindNodeByAnimationId(unsigned);
};
#define DAO_ANIMBASE_CLASS_DECLARED
#include "AnimBase/ClipEventsEntry.h"
#undef DAO_ANIMBASE_CLASS_DECLARED

class CCObject;
class SEffectsHolder {
public:
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1c();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2c();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3c();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4c();
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual void v5c();
    virtual AnimBase* GetAnimation();
};
class CCCreature;
class CCObject {
public:
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0c();
    virtual CCCreature* v10();
    int AnimationLength(int);
    bool HasAnimation(int);
    void AddSubAction(int, CDataArrays*, int, unsigned char, int);
};

class CCCreature : public CCObject {
public:
    virtual void v14();
    virtual void v18();
    virtual void v1c();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2c();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3c();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4c();
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual void v5c();
    virtual void v60();
    virtual void v64();
    virtual void v68();
    virtual void v6c();
    virtual void v70();
    virtual void v74();
    virtual void v78();
    virtual void v7c();
    virtual void v80();
    virtual void v84();
    virtual void v88();
    virtual void v8c();
    virtual void v90();
    virtual void v94();
    virtual void v98();
    virtual float PersonalSpace();
    int pad04[27];
    SEffectsHolder animation;
    int pad74[43];
    Vector4 position;
    Vector4 direction;
    int pad140[69];
    int unk254;
    void DisableControllerCollision();
};
struct CClientExoApp {
    int pad[70];
    Pathfinding::World* world;
};
extern CClientExoApp* g_clientExoApp;
struct __declspec(align(16)) Location {
    Vector4 pos, dir;
    int area;
    __forceinline void Set(const Vector4& p, const Vector4& d, int a) {
        *(__m128*)&pos = *(__m128*)&p;
        *(__m128*)&dir = *(__m128*)&d;
        area = a;
    }
};
#include "CSubActionController.h"
class CSSubActionHandler : public CSubActionController {
public:
    static float s_flyMaxDistance;
    int Fly(SubAction*, CCObject*);
};

// FUNCTION: 0x007A2B60
int CSSubActionHandler::Fly(SubAction* subAction, CCObject* owner) {
    static float s_flyTurnMaxDistance = 15.0f;
    static float s_flyDefaultEventFraction = 0.7f;
    static float s_flySmallTurnMaxDegrees = 45.0f;
    static float s_flyMediumTurnMaxDegrees = 120.0f;
    CCCreature* creature = owner->v10();
    if (creature) {
        struct {
            Vector4 goal, facing;
        } vectors;
        Vector4 work;
        Vector3* v = subAction->data->GetVector(0);
        vectors.goal.x = v->x;
        vectors.goal.y = v->y;
        vectors.goal.z = v->z;
        v = subAction->data->GetVector(1);
        vectors.facing.x = v->x;
        vectors.facing.y = v->y;
        vectors.facing.z = v->z;
        float angle = Vector3::ToAngle(*(Vector3*)&vectors.facing);
        _mm_store_ps(&work.x, _mm_sub_ps(_mm_load_ps(&creature->position.x), _mm_load_ps(&vectors.goal.x)));
        float zero = 0;
        float distance = (float)sqrt((work.x*work.x+work.y*work.y)+zero*zero);
        union {
            float* cosOut;
            int length;
        } calculation;
        float sine;
        float cosine;
        float radians = (float)(-angle*0.017453279346227646);
        calculation.cosOut = &cosine;
        DAO_SinCos(radians, &sine, calculation.cosOut);
        work.x = sine;
        work.y = cosine;
        work.z = 0;
        cosine = Vector3::SignedAngleBetween(&work, &creature->direction);
        if (distance < 0.000001f && fabs(cosine)<0.000001f) return 1;
        if (distance > s_flyMaxDistance) return -4;
        CDataArrays* arrays = subAction->data;
        const int walkOverride = arrays->GetFlag(0);
        if (!walkOverride) {
            CClientExoApp* app = g_clientExoApp;
            struct {
                Location b, a;
            } locations;
            locations.a.Set(creature->position, creature->direction, creature->unk254);
            locations.b.Set(vectors.goal, vectors.facing, creature->unk254);
            if (!app->world->CanWalkStraight(&locations.a, &locations.b, 1, 1)) return -4;
        }
        int anim = 0xfc;
        if (distance < s_flyTurnMaxDistance) {
            anim = 0xfb;
            if (distance < creature->PersonalSpace()) {
                if (cosine>0) {
                    if (cosine<s_flySmallTurnMaxDegrees) {
                        if (creature->HasAnimation(0x171)) {
                            anim = 0x171;
                            angle = (float)(angle+30.0);
                        }
                    }
                    else if (cosine >= s_flySmallTurnMaxDegrees && cosine <= s_flyMediumTurnMaxDegrees) {
                        if (creature->HasAnimation(0x120)) {
                            anim = 0x120;
                            angle = (float)(angle+90.0);
                        }
                    }
                    else if (cosine>s_flyMediumTurnMaxDegrees && creature->HasAnimation(0x16f)) {
                        anim = 0x16f;
                        angle = (float)(angle+180.0);
                    }
                }
                else {
                    if (cosine> -s_flySmallTurnMaxDegrees) {
                        if (creature->HasAnimation(0x172)) {
                            anim = 0x172;
                            angle = (float)(angle-30.0);
                        }
                    }
                    else if (cosine <= -s_flySmallTurnMaxDegrees && cosine >= -s_flyMediumTurnMaxDegrees) {
                        if (creature->HasAnimation(0x121)) {
                            anim = 0x121;
                            angle = (float)(angle-90.0);
                        }
                    }
                    else if (cosine< -s_flyMediumTurnMaxDegrees && creature->HasAnimation(0x170)) {
                        anim = 0x170;
                        angle = (float)(angle-180.0);
                    }
                }
            }
        }
        AnimBase::ClipEventsEntry* entry = creature->animation.GetAnimation()->FindNodeByAnimationId(anim);
        if (!entry || entry->GetEventTimeMs(0x23) == -1) creature->DisableControllerCollision();
        float fraction = s_flyDefaultEventFraction;
        if (entry) {
            int event = entry->GetEventTimeMs(0x24);
            calculation.length = creature->AnimationLength(anim);
            if (event != -1 && calculation.length>0) fraction = (float)event/(float)calculation.length;
        }
        CDataArrays* data = new CDataArrays;
        data->SetInteger(0, anim);
        data->SetFlag(1, 1);
        data->SetFlag(2, 1);
        data->SetVector(1, &vectors.goal);
        data->SetFloat(2, angle);
        data->SetFloat(1, fraction);
        creature->AddSubAction(0x25, data, 0, 1, 0);
        return 1;
    }
    return -1;
}
