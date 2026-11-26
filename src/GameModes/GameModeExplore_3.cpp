#include "CClientExoApp.h"
#include <GameModeExplore.h>
#include "GameModeExplore.h"
#include "CCCreature.h"
#include "CCArea.h"
#include "EffectsHolder.h"
#include "CCParty.h"
#include "CCCombatData.h"
#include "MessageRegistry.h"
#include "PerformPrimaryActionOnTargetUnderCursorMessage.h"

class CameraControllerBase {
public:
    void SetTarget(void* target);
};

class GameModeController {
public:
    int pad0[24];
    CameraControllerBase* cameraController;
};




struct FocusCameraOnObjectMessage {
    int unk0;
    void* target;
};

struct __declspec(align(16)) Vec3f {
    float x;
    float y;
    float z;
};

class Hit {
public:
    float x;
    float y;
    float z;
};

// From src/GameModes/0x0070B9B0_GameModeExplore_HandleMessage_FocusCameraOnObject.cpp
// FUNCTION: 0x0070B9B0
bool GameModeExplore::HandleMessage_FocusCameraOnObject(const ::FocusCameraOnObject& messageRef)
{
    FocusCameraOnObjectMessage* message = (FocusCameraOnObjectMessage*)&messageRef;
    GameModeController* gmc = g_clientExoApp->gameModeController;
    if (gmc != 0 && gmc->cameraController != 0) {
        gmc->cameraController->SetTarget(message->target);
    }
    return true;
}

// From src/GameModes/0x0070D490_GameModeExplore_TeleportPlayerToCursor.cpp
// FUNCTION: 0x0070D490
void GameModeExplore::TeleportPlayerToCursor()
{
    if (!groundWalkable)
        return;
    Hit* hit = (Hit*)cursorHit;
    if (!hit)
        return;
    Vec3f pos;
    pos.x = hit->x;
    pos.y = hit->y;
    pos.z = hit->z;
    CCCreature* obj = g_clientExoApp->GetControlledCreature();
    if (!obj)
        return;
    CCArea* area = obj->Area();
    if (!area)
        return;
    ((EffectsHolder*)(SEffectsHolder*)obj)->RemoveSyncEffects();
    obj->syncAlign.SetRate(0.0f);
    obj->syncAlign.StopPartnerRate();
    obj->ReplayEffectAnimation(1);
    obj->SetPosition((Math::Vector4f*)&pos, false);
    obj->QueueJumpToLocation(&pos, area->CGameObject_data.Get(), 0, 0, 0);
}

// From src/GameModes/0x00712DE0_GameModeExplore_HandleMessage_SelectHostileUnderCursorMessage.cpp
// FUNCTION: 0x00712DE0
bool GameModeExplore::HandleMessage_SelectHostileUnderCursorMessage(void* message)
{
    CCParty* party = g_clientExoApp->GetParty();
    if (party != 0) {
        ECBase::ECDynArray<CCCreature*> targets(0);
        party->GetSelectionFiltered(0x80, &targets);
        ObjectId cursor = cursorObject;
        for (unsigned int i = 0; i < targets.size(); ++i) {
            CCCreature* creature = targets[i];
            int controlledId = (g_clientExoApp == 0) ? -1 : g_clientExoApp->GetControlledCreatureId();
            if (GetHostileTargetOfCreatureId(controlledId) != -1) {
                PerformPrimaryActionOnTargetUnderCursorMessage msg;
                Messages::Send(&msg, this);
            }
            if (creature != 0 && creature->combatData != 0) {
                creature->combatData->attackTargetId = cursor;
            }
        }
    }
    return true;
}
