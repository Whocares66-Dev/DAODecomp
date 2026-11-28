#include "GameModePartyPicker.h"
#include "AnimBase.h"
#include "CCCreature.h"
#include "VfxManager.h"

extern Vector3 g_partyPickerMouseOverTint;

// FUNCTION: 0x00765360
GameModePartyPicker::StageEntry::StageEntry()
{
    creature = 0;
    clone = 0;
    state = 0;
    isLeader = false;
    removeAnimation = 1;
    addAnimation = 1;
    slot = -1;
    stature = 1;
    vfx = 0;
    vfxHandle = -1;
}

// FUNCTION: 0x00765390
GameModePartyPicker::StageEntry::StageEntry(unsigned int creatureId, CCCreature *stageClone, int entryState,
                                            bool isHero, int key, int entryStature, int effectRow)
{
    creature = creatureId;
    clone = stageClone;
    state = entryState;
    isLeader = isHero;
    sortKey = key;
    removeAnimation = 1;
    addAnimation = 1;
    slot = -1;
    stature = entryStature;
    vfx = effectRow;
    vfxHandle = -1;
}

// FUNCTION: 0x007653E0
GameModePartyPicker::StageEntry::~StageEntry()
{
    if (vfxHandle != -1)
    {
        VfxManager::Get()->Remove(vfxHandle, true);
    }
}

// FUNCTION: 0x00765470
void GameModePartyPicker::StageEntry::SetTint(Vector3 color, float amount)
{
    AnimBase *animation = clone->GetAnimation();
    if (animation != 0)
    {
        animation->SetTintColor(&color, false);
        animation->SetColorAlpha(amount);
    }
}

// FUNCTION: 0x00765830
void GameModePartyPicker::StageEntry::RefreshTint()
{
    static float s_unavailableTintAmount = 0.85f;
    switch (state)
    {
    case 1:
        SetTint(g_partyPickerMouseOverTint, 0.0f);
        break;
    case 3:
        SetTint(g_partyPickerMouseOverTint, s_unavailableTintAmount);
        break;
    default:
        SetTint(g_partyPickerMouseOverTint, 0.0f);
        break;
    }
}

// FUNCTION: 0x00765880
void GameModePartyPicker::StageEntry::Update(float dt)
{
    clone->DispatchAnimationEvents(false);
    clone->UpdateLookAt(dt);
    clone->UpdateCoarseSelectionActor();
    clone->UpdateMovement(dt);
    if (clone->field_0xCF4 != 0)
    {
        clone->field_0xCF4 = 0;
        EndEffect(0);
    }
}
