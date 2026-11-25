#include "SmartData/Attribute.h"
// Candidate for 0x00711940 GameModeExplore::HandleMessage_PerformAbilityOnPlayerMessage. Check: python tools/daocheck.py <this file>



class CClientExoApp {
public:
    int GetObjectById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

__declspec(align(16)) struct Vec3 {
    float x;
    float y;
    float z;
};

struct AbilityMessage {
    int pad0;
    unsigned int id;
};

// keeps its own GameModeExplore: C2146 syntax error : missing ';' before identifier 'g_abilityTargeting'
class GameModeExplore {
public:
    struct AbilityTargeting {
        char pad0[0x40];
        int ability;
        int pad44;
        int item;
        int pad4C;
        int caster;
        int scriptRequest;
    };
    static AbilityTargeting g_abilityTargeting;

    int GetAimTargetType();
    bool ValidTarget(void* target, int aimType);
    void DeliverTargetEvent(int targetId, void* point);
    void EndTargeting();
    void UseAbility(int a, int b, int c, int d, int e);
    bool HandleMessage_PerformAbilityOnPlayerMessage(void* message);
};

// FUNCTION: 0x00711940
bool GameModeExplore::HandleMessage_PerformAbilityOnPlayerMessage(void* message)
{
    char* obj = (char*)g_clientExoApp->GetObjectById(((AbilityMessage*)message)->id);
    int aim = ((GameModeExplore*)&g_abilityTargeting)->GetAimTargetType();
    if (ValidTarget(obj, aim)) {
        int ability = g_abilityTargeting.ability;
        if (ability != 0) {
            Vec3 v;
            v.x = 0.0f;
            v.y = 0.0f;
            v.z = 0.0f;
            UseAbility(ability, g_abilityTargeting.caster, g_abilityTargeting.item,
                       ((SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)(obj + 4))->Get(), (int)&v);
            return true;
        }
        if (g_abilityTargeting.scriptRequest != 0) {
            ((GameModeExplore*)&g_abilityTargeting)->DeliverTargetEvent(
                ((SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)(obj + 4))->Get(), obj + 0x120);
            EndTargeting();
        }
    }
    return true;
}
