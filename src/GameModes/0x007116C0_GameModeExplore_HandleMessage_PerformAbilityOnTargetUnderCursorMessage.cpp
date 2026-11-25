#include <xmmintrin.h>
// Candidate for 0x007116C0 GameModeExplore::HandleMessage_PerformAbilityOnTargetUnderCursorMessage.


namespace SmartData {
class Attribute {
public:
    int Get();
};
}

namespace Math {
struct Vector4f {
    float x, y, z, w;
    static float Distance2D(const Vector4f* a, const Vector4f* b);
};
}

struct __declspec(align(16)) Vector3 {
    float x, y, z;
    static void* Normalized(void* out, const Vector3* v);
    static void* Scale3(void* out, const float* v, float s);
};

struct AbilityTargeting {
    char pad0[0x14];
    int shape;
    char pad18[0x28];
    int ability;
    int pad44;
    int item;
    int pad4C;
    int caster;
    int scriptRequest;
};

namespace world { struct Hit { Math::Vector4f point; }; }

struct CCObject {
    char pad0[4];
    SmartData::Attribute objectId;
    char pad5[0x120 - 5];
    Math::Vector4f position;
};

class CClientExoApp {
public:
    CCObject* GetObjectById(unsigned int id);
};

#include <CRules.h>

extern CClientExoApp* g_clientExoApp;
extern CRules* g_rules;

#define DAOH_STATIC_g_abilityTargeting AbilityTargeting
#define DAOH_STATIC_g_abilityTargetShape int
#define DAOH_STATIC_s_guiTargetedPlayer SmartData::Attribute
#include <GameModeExplore_view.h>

SmartData::Attribute GameModeExplore::s_guiTargetedPlayer;
AbilityTargeting GameModeExplore::g_abilityTargeting;

// FUNCTION: 0x007116C0
bool GameModeExplore::HandleMessage_PerformAbilityOnTargetUnderCursorMessage(void* message)
{
    CCObject* object;
    __declspec(align(16)) Math::Vector4f diff;
    __declspec(align(16)) Math::Vector4f point;
    struct { int range; float radius; } values;
    object = g_clientExoApp->GetObjectById(s_guiTargetedPlayer.Get());
    if (object != 0) {
        int aim = ((GameModeExplore*)&g_abilityTargeting)->GetAimTargetType();
        if (ValidTarget(object, aim)) {
            int ability = g_abilityTargeting.ability;
            if (ability != 0) {
                point.x = 0.0f;
                point.y = 0.0f;
                point.z = 0.0f;
                UseAbility(ability, g_abilityTargeting.caster, g_abilityTargeting.item,
                           object->objectId.Get(), (int)&point);
                return true;
            }
            if (g_abilityTargeting.scriptRequest == 0) return true;
            ((GameModeExplore*)&g_abilityTargeting)->DeliverTargetEvent(object->objectId.Get(), &object->position);
            EndTargeting();
            return true;
        }
        return true;
    }

    int cursorObj = cursorObject;
    world::Hit* hit = static_cast<world::Hit*>(cursorHit);
    if (cursorObj != -1) {
        int aim2 = ((GameModeExplore*)&g_abilityTargeting)->GetAimTargetType();
        if (AimObjectValid(cursorObj, aim2)) {
            int ability2 = g_abilityTargeting.ability;
            if (ability2 != 0) {
                point.x = 0.0f;
                point.y = 0.0f;
                point.z = 0.0f;
                UseAbility(ability2, g_abilityTargeting.caster,
                           g_abilityTargeting.item, cursorObj, (int)&point);
            } else if (g_abilityTargeting.scriptRequest != 0) {
                CCObject* o = g_clientExoApp->GetObjectById(cursorObj);
                if (o != 0) {
                    ((GameModeExplore*)&g_abilityTargeting)->DeliverTargetEvent(cursorObj, &o->position);
                    EndTargeting();
                }
            }
        }
    }

    if (hit == 0) return true;
    point.x = hit->point.x;
    point.y = hit->point.y;
    point.z = hit->point.z;
    if (g_abilityTargetShape == 2) {
        g_rules->GetInt(1, g_abilityTargeting.ability, 0x81f2a384, &values.range);
        g_rules->GetFloat(0x86, values.range, 0x45bd822c, &values.radius);
        CCObject* o = g_clientExoApp->GetObjectById(g_abilityTargeting.caster);
        if (o != 0) {
            Math::Vector4f* p = &o->position;
            if (Math::Vector4f::Distance2D(&point, p) > values.radius) {
                *(__m128*)&diff = _mm_sub_ps(*(__m128*)&point, *(__m128*)p);
                __declspec(align(16)) Vector3 norm;
                *(__m128*)&point = _mm_add_ps(_mm_load_ps((const float*)p), _mm_load_ps((const float*)((Math::Vector4f*)Vector3::Scale3(&diff, (const float*)Vector3::Normalized(&norm, (const Vector3*)&diff), values.radius))));
            }
        }
    }
    if (g_abilityTargeting.ability != 0) {
        UseAbility(g_abilityTargeting.ability, g_abilityTargeting.caster,
                   g_abilityTargeting.item, -1, (int)&point);
        return true;
    }
    if (g_abilityTargeting.scriptRequest == 0) return true;
    ((GameModeExplore*)&g_abilityTargeting)->DeliverTargetEvent(-1, &point);
    EndTargeting();
    return true;
}
