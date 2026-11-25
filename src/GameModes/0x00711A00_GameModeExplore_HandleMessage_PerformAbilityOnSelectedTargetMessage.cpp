#include "SmartData/Attribute.h"
class CClientExoApp {
public:
    int GetObjectById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;
extern int g_selectedTarget;

__declspec(align(16)) struct Vec3 {
    float x, y, z;
};

// keeps its own GameModeExplore: C2039 'ability' : is not a member of 'GameModeExplore'
class GameModeExplore {
public:
    bool HandleMessage_PerformAbilityOnSelectedTargetMessage(void* message);
    int GetAimTargetType();
    bool ValidTarget(void* target, int aimType);
    void DeliverTargetEvent(int targetId, void* point);
    void EndTargeting();
    void UseAbility(int a, int b, int c, int d, int e);
    char pad0[0x40];
    int ability;
    int unk44;
    int item;
    int unk4C;
    int caster;
    int scriptRequest;
    static GameModeExplore g_abilityTargeting;
};

// FUNCTION: 0x00711A00
bool GameModeExplore::HandleMessage_PerformAbilityOnSelectedTargetMessage(void* message)
{
    int* target = (int*)g_clientExoApp->GetObjectById(g_selectedTarget);
    int aim = g_abilityTargeting.GetAimTargetType();
    if (ValidTarget(target, aim)) {
        int ability = g_abilityTargeting.ability;
        if (ability != 0) {
            float zero = 0.0f;
            Vec3 v;
            v.x = zero;
            v.y = zero;
            v.z = zero;
            UseAbility(ability, g_abilityTargeting.caster, g_abilityTargeting.item,
                       ((SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)(target + 1))->Get(), (int)&v);
            return true;
        }
        if (g_abilityTargeting.scriptRequest != 0) {
            g_abilityTargeting.DeliverTargetEvent(
                ((SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)(target + 1))->Get(), target + 0x48);
            EndTargeting();
        }
    }
    return true;
}
