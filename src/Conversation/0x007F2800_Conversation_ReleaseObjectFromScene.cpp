#include <windows.h>
#include "ObjectTimer.h"

namespace std {
struct wstring {
    int pad[7];
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace Math {
struct Vector4f { float x, y, z, w; };
struct Vector3 { float x, y, z; };
}

namespace SmartData {
class Attribute {
public:
    int value;
    unsigned int Get();
};
}

class CCObject;
class CCCreature;
class CCPlaceable;
class AnimBase;
class ModelPart;
class ModelObject;
class LookAt;
class MovementController;
class ObjectTimer;
class ScriptVariableTable;
class CClientExoApp;
class CCArea;
class CCParty;
class MovementPath;

extern CClientExoApp* g_clientExoApp;



class SEffectsHolder {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C();
    virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4C();
    virtual void vf50(); virtual void vf54(); virtual void vf58(); virtual void vf5C();
    virtual AnimBase* GetAnimation();   // slot 24 (+0x60)
};

class AnimBase {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C();
    virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4C();
    virtual void vf50(); virtual void vf54(); virtual void vf58(); virtual void vf5C();
    virtual void vf60(); virtual void vf64(); virtual void vf68(); virtual void vf6C();
    virtual void vf70(); virtual void vf74(); virtual void vf78(); virtual void vf7C();
    virtual void vf80();                // slot 32 (+0x80)
    bool SetPosition(Math::Vector4f* position);
    bool SetFacingFromDirection(Math::Vector3* direction, bool useElevation);
    void SetCurrentAnimation(int animId, float speed, float blend, float startOffset, const std::wstring* name, const std::wstring* treeName, bool startRootMotion);
    void ReapplyCurrentAnimation();
};

class ModelPart {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();  // slot 3
};

class ModelObject {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18();
    virtual void vf1C(); virtual void vf20(); virtual void vf24(); virtual void vf28();
    virtual void vf2C(); virtual void vf30(); virtual void vf34(); virtual void vf38();
    virtual void vf3C(); virtual void vf40(); virtual void vf44(); virtual void vf48();
    virtual ModelPart* vf4C();  // slot 19 (+0x4C)
};

class MovementController {
public:
    char pad0[0x75];
    unsigned char enabled;
    void HardStop();
};

class LookAt {
public:
    char pad0[0x16c];
    unsigned char enabled;
    void ResetToNeutral();
    void ClearEyeOffsetRotation();
    void SetTurnSpeedMultiplier(float multiplier);
};



class ScriptVariableTable {
public:
    int ForScript_GetLocalInt(const void* key);
    __forceinline int GetLocalInt(unsigned index)
    {
        int key[2] = {0, index};
        return ForScript_GetLocalInt(key);
    }
};

class MovementPath;

class CCParty {
public:
    int IsInPartyPool(unsigned int value);
};

class CClientExoApp {
public:
    CCParty* GetParty();
    CCArea* GetControlledCreatureArea();
};

class CCArea {
public:
    int GetSafeLocation(const Math::Vector4f* position, float maxRadius, MovementPath* path, int reachable, Math::Vector4f* out, bool snap, int creatureCheck, float minRadius);
};

class CCObject {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual CCCreature* ReturnZero_10();   // slot 4 (+0x10)
    virtual void vf14(); virtual void vf18(); virtual void vf1C(); virtual void vf20();
    virtual CCPlaceable* ReturnZero_24();  // slot 9 (+0x24)
    SmartData::Attribute attr4;
    char pad0[0x70 - 8];
    SEffectsHolder anim70;
    char pad1[0x120 - 0x74];
    Math::Vector4f position;
    Math::Vector3 orientation;
    char pad2[0x2b8 - 0x13c];
    ObjectTimer* timer2b8;
    char pad3[0x2e0 - 0x2bc];
    ScriptVariableTable scriptVariables;
    void RestoreLodState();
    ModelObject* GetModelObject();
    void SetPosition(const Math::Vector4f* position, bool force);
    void ReplayEffectAnimation(unsigned char playPause);
};

class CCCreature : public CCObject {
public:
    char pad4[0xa30 - sizeof(CCObject)];
    MovementController movementController;
    void RebuildAppearanceFromEquipment();
    MovementPath* Movement();
    void SnapToGround(float* position);
    void CreatePhysicsController(float unusedA, float unusedB);
    bool ApplySpawnDead();
    void UpdateLightSubsetIndex();
    LookAt* GetLookAt();
    void ResumeLookAt();
};

class CCPlaceable : public CCObject {
public:
    void SnapToCurrentState();
};

class Conversation {
public:
    static void __cdecl ReleaseObjectFromScene(CCObject* param_1);
    static void __cdecl SendAmbientContinue(CCCreature* creature);
};

// FUNCTION: 0x007F2800
void __cdecl Conversation::ReleaseObjectFromScene(CCObject* param_1)
{
    if (param_1 == 0) return;
    param_1->RestoreLodState();
    CCCreature* creature = param_1->ReturnZero_10();
    CCPlaceable* placeable = param_1->ReturnZero_24();
    if (creature == 0 && placeable == 0) return;
    AnimBase* anim = param_1->anim70.GetAnimation();
    if (anim != 0) {
        if (creature != 0) {
            creature->RebuildAppearanceFromEquipment();
            if (g_clientExoApp->GetControlledCreatureArea() != 0) {
                int inPool = g_clientExoApp->GetParty()->IsInPartyPool(creature->attr4.Get());
                __declspec(align(16)) Math::Vector4f pos;
                if (inPool) {
                    pos.x = 0.0f; pos.y = 0.0f; pos.z = 0.0f;
                    CClientExoApp* app = g_clientExoApp;
                    int r = app->GetControlledCreatureArea()->GetSafeLocation(&creature->position, 20.0f, creature->Movement(), 1, &pos, true, 0, 0.0f);
                    if (r == 1) creature->SetPosition(&pos, false);
                } else {
                    pos.x = creature->position.x;
                    pos.y = creature->position.y;
                    pos.z = creature->position.z;
                    creature->SnapToGround(&pos.x);
                    creature->SetPosition(&pos, false);
                }
            }
            if (&param_1->scriptVariables != 0) {
                CCParty* party = g_clientExoApp->GetParty();
                int bits = param_1->scriptVariables.GetLocalInt(1);
                bool sendIt = false;
                if (bits & 1) {
                    if (party == 0 || !party->IsInPartyPool(creature->attr4.Get())) sendIt = true;
                }
                if (sendIt) {
                    SendAmbientContinue(creature);
                } else {
                    std::wstring a(L"");
                    std::wstring b(L"");
                    anim->SetCurrentAnimation(1, 1.0f, 2.5f, 0.0f, &b, &a, true);
                }
                anim->ReapplyCurrentAnimation();
                AnimBase* ab = creature->anim70.GetAnimation();
                ab->vf80();
                ModelPart* mp = creature->GetModelObject()->vf4C();
                mp->vf0C();
            }
        }
        anim->SetPosition(&param_1->position);
        anim->SetFacingFromDirection(&param_1->orientation, true);
    }
    if (creature != 0) {
        creature->movementController.enabled = 1;
        creature->movementController.HardStop();
        creature->GetLookAt()->ResetToNeutral();
        creature->GetLookAt()->ClearEyeOffsetRotation();
        LookAt* l = creature->GetLookAt();
        l->enabled = 1;
        creature->GetLookAt()->SetTurnSpeedMultiplier(1.0f);
        creature->ResumeLookAt();
        creature->CreatePhysicsController(-1.0f, -1.0f);
        creature->timer2b8->Update();
        bool playPause = creature->ApplySpawnDead();
        creature->ReplayEffectAnimation(playPause);
        creature->UpdateLightSubsetIndex();
    }
    if (placeable != 0) {
        AnimBase* ab = placeable->anim70.GetAnimation();
        ab->vf68();
        placeable->timer2b8->Update();
        placeable->SnapToCurrentState();
    }
}
