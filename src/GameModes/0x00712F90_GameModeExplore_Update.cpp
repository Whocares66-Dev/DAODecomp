#include <xutility>
// Supply the literal-construction overload omitted by the minimal header,
// without changing the verified string's data layout.
#include "InputModes.h"

// The input mode names are the caller's temporaries (no /GS buffer cookie, as the original): inline helpers
// taking them by const reference (AGENTS.md's string rules).
__forceinline void PopInputMode(const ECBase::ECString& name)
{
    static_cast<InputModes*>(InputModes::Get())->Pop(name);
}



class ScreenFade {
public:
    char pad0[0x1c];
    float colorFadeValue;
    void SetColorFade(float value);
};
class CCParty {
public:
    void UpdateMemberGuiStats();
    void UpdateHostileIndicators(float dt);
};
class CCCreature {
public:
    void UpdateAbilityEffectStatus();
};
class CClientExoApp {
public:
    char pad0[0x100];
    char worldClocksStopped;
    char pad101[0x53];
    ScreenFade* screenFade;
    CCParty* GetParty();
    int GetControlledCreatureId();
    void SetPaused(int a, int b);
};
extern CClientExoApp* g_clientExoApp;

class CameraRig {
public:
    bool IsPositionBlending();
};
class Input {
public:
    static Input* __cdecl Get();
    bool IsDown(const int& key);
    int* AxisPair(int* out, const int& key);
};
class AbilityTargeting {
public:
    int Get();
};

void* GetControlledCreature();

extern float DAT_00B16154;

class GameMode {
public:
    char pad0[0x58];
    CameraRig* cameraRig;
    char pad5c[8];
    int positionBlendFlag;
    void ProcessGUIRequest();
    void Update(float dt);
};

// keeps its own GameModeExplore: C2227 left of '->IsPositionBlending' must point to class/struct/union/generic type
class GameModeExplore : public GameMode {
public:
    char pad68[0xbc - 0x68];
    int controlledAttackTarget;
    float unkC0;
    bool unkC4;
    float unkC8;
    char padCC[0x6e4 - 0xcc];
    float pickTimer;

    static float s_postCutsceneInputFilterTimer;
    static AbilityTargeting g_abilityTargeting;

    void CheckTargeting();
    void UpdateCursor();
    void UpdateHighlightedObject();
    void UpdatePartyFollowers();
    void UpdateSelectedTargetMarker();
    int AttackTargetById(int id);
    void UpdateInteractionMarkers();
    void UpdateDragSelect();
    void UpdateHoverObject();
    void UpdatePlayerSteering(float dt);
    void UpdateAim();
    void Update(float dt);
};

// FUNCTION: 0x00712F90
void GameModeExplore::Update(float dt)
{
    CheckTargeting();
    float zero = 0.0f;
    if (s_postCutsceneInputFilterTimer != zero) {
        s_postCutsceneInputFilterTimer = s_postCutsceneInputFilterTimer - dt;
        if (s_postCutsceneInputFilterTimer <= zero) {
            {
                PopInputMode(L"PostCutsceneInputFilter");
            }
            s_postCutsceneInputFilterTimer = zero;
        }
    }
    pickTimer = pickTimer - dt;
    if (pickTimer < zero || g_abilityTargeting.Get() != 0) {
        pickTimer = 0.06666667f;
        UpdateCursor();
        UpdateHighlightedObject();
    }
    struct { int x, y; } axis;
    Input::Get()->AxisPair(&axis.x, 0x2b);
    if (axis.x == -1 && axis.y == -1)
        pickTimer = -1.0f;
    UpdatePartyFollowers();
    UpdateSelectedTargetMarker();
    if (AttackTargetById(g_clientExoApp->GetControlledCreatureId()) != -1)
        controlledAttackTarget = AttackTargetById(g_clientExoApp->GetControlledCreatureId());
    UpdateInteractionMarkers();
    if (Input::Get()->IsDown(0x3d) || Input::Get()->IsDown(0x46))
        g_clientExoApp->SetPaused(1, 0);
    UpdateDragSelect();
    UpdateHoverObject();
    if (g_clientExoApp->worldClocksStopped == 0)
        UpdatePlayerSteering(dt);
    if (positionBlendFlag == 1 && !cameraRig->IsPositionBlending())
        positionBlendFlag = 0;
    if (g_clientExoApp->screenFade->colorFadeValue > zero) {
        if (!unkC4) {
            unkC0 = 0.0f;
            unkC4 = true;
            unkC8 = g_clientExoApp->screenFade->colorFadeValue;
        }
        float v = unkC0 + dt;
        unkC0 = v;
        if (v >= DAT_00B16154) {
            v = (float)(unkC8 - (v - 2.0) * 0.5);
            if (v < 0.0f) {
                v = 0.0f;
                unkC4 = false;
            }
            g_clientExoApp->screenFade->SetColorFade(v);
        }
    }
    CCCreature* c = (CCCreature*)GetControlledCreature();
    if (c)
        c->UpdateAbilityEffectStatus();
    CCParty* p = g_clientExoApp->GetParty();
    if (p) {
        p->UpdateMemberGuiStats();
        p->UpdateHostileIndicators(dt);
    }
    UpdateAim();
    GameMode::ProcessGUIRequest();
    GameMode::Update(dt);
}
