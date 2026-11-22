#include <CRules.h>

namespace SmartData {
template<class T> class Attribute {
public:
    int data[4];
    T Get();
};
}

namespace std {
class wstring {
    int data[7];
};
}

class CCCreatureStats {
public:
    unsigned int IsModeOn(int ability);
    int CanUseAbility(unsigned int ability, int* out, std::wstring* item);
};

class CCObject {
public:
    int unk0;
    SmartData::Attribute<unsigned int> id;
    int pad14[(0xb8 - 0x14) / 4];
    std::wstring tagText;
};

class CCCreature {
public:
    int pad0[0x7c4 / 4];
    SmartData::Attribute<CCCreatureStats*> stats;
};

class CClientExoApp {
public:
    CCCreature* GetCreatureById(unsigned int id);
    CCObject* GetObjectById(unsigned int id);
};

class Input {
public:
    static Input* Get();
    bool IsDown(int* key);
};

struct PerformAbilityMessage {
    int unk0;
    int ability;
    int caster;
    int item;
};

struct __declspec(align(16)) Vector3 {
    float x, y, z;
    __forceinline Vector3() : x(0.0f), y(0.0f), z(0.0f) {}
};

struct AbilityTargeting {
    int pad0[0x40 / 4];
    int ability;
};

extern CRules* g_rules;
extern CClientExoApp* g_clientExoApp;
extern unsigned int g_selectedTarget;

class GameModeExplore {
public:
    static bool g_aimRemake;
    static int g_abilityTargetAoeIdx;
    static int g_abilityTargetShape;
    static AbilityTargeting g_abilityTargeting;

    int AttackTarget(CCCreature* creature);
    void BeginTargeting(int ability, int caster, int item);
    bool ValidTarget(CCObject* target, int flags);
    void UseAbility(int ability, int caster, int item, unsigned int target, const Vector3& point);
    bool HandleMessage_PerformAbilityMessage(PerformAbilityMessage* message);
};

// FUNCTION: 0x00711B50
bool GameModeExplore::HandleMessage_PerformAbilityMessage(PerformAbilityMessage* message)
{
    CCCreature* creature;
    struct {
        int targetFlags;
        union { std::wstring* itemTag; int key; };
        int abilityType;
        union { int modeOn; int useAttackTarget; };
    } locals;

    locals.targetFlags = 0;
    g_rules->GetInt(1, message->ability, 0xf642429, &locals.targetFlags);
    if (locals.targetFlags != 0) {
        g_aimRemake = true;
        locals.abilityType = 0;
        g_rules->GetInt(1, message->ability, 0xacefc4c2, &locals.abilityType);
        locals.modeOn = -1;
        creature = g_clientExoApp->GetCreatureById(message->caster);
        if (creature && creature->stats.Get()) {
            CCCreatureStats* stats = creature->stats.Get();
            locals.modeOn = stats->IsModeOn(message->ability);
        }

        locals.itemTag = 0;
        CCObject* itemObject = g_clientExoApp->GetObjectById(message->item);
        if (itemObject) {
            locals.itemTag = &itemObject->tagText;
        }

        int usable = 1;
        if (creature) {
            CCCreatureStats* stats = creature->stats.Get();
            usable = stats->CanUseAbility(message->ability, 0, locals.itemTag);
        }
        if (!usable) {
            return true;
        }

        if (locals.targetFlags == 1) {
            UseAbility(message->ability, message->caster, message->item, message->caster, Vector3());
        } else {
            locals.key = 0x2f;
            if (Input::Get()->IsDown(&locals.key) && (locals.targetFlags & 1)) {
                UseAbility(message->ability, message->caster, message->item, message->caster, Vector3());
            } else if (locals.abilityType == 2 && locals.modeOn == 1) {
                UseAbility(message->ability, message->caster, message->item, message->caster, Vector3());
            } else {
                locals.useAttackTarget = 0;
                g_rules->GetInt(1, message->ability, 0x1c7ca631, &locals.useAttackTarget);
                bool beginTargeting = false;
                if (g_clientExoApp->GetObjectById(g_selectedTarget)) {
                    if (ValidTarget(g_clientExoApp->GetObjectById(g_selectedTarget), locals.targetFlags)) {
                        UseAbility(message->ability, message->caster, message->item, g_selectedTarget, Vector3());
                    } else {
                        BeginTargeting(message->ability, message->caster, message->item);
                    }
                } else if (locals.useAttackTarget) {
                    CCCreature* caster = g_clientExoApp->GetCreatureById(message->caster);
                    if (caster) {
                        CClientExoApp* app = g_clientExoApp;
                        CCObject* target = app->GetObjectById(AttackTarget(caster));
                        if (target && ValidTarget(target, locals.targetFlags)) {
                            UseAbility(message->ability, message->caster, message->item, target->id.Get(),
                                       Vector3());
                        } else {
                            beginTargeting = true;
                        }
                    }
                } else {
                    beginTargeting = true;
                }
                if (beginTargeting) {
                    BeginTargeting(message->ability, message->caster, message->item);
                }
            }
        }

        g_rules->GetInt(1, g_abilityTargeting.ability, 0x5d3e0787, &g_abilityTargetAoeIdx);
        if (g_abilityTargetAoeIdx > 0) {
            g_abilityTargetShape = 1;
            return true;
        }
        g_rules->GetInt(1, g_abilityTargeting.ability, 0x2eb7565c, &g_abilityTargetShape);
    }
    return true;
}
