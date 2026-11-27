#include "PartyFollow.h"
#include "CCParty.h"
#include "CCCreature.h"
#include "CClientExoApp.h"
#include "GameModeController.h"
#include "CurrentActionQueue.h"
#include "SubAction.h"
#include "Math/Vector3.h"

// FUNCTION: 0x00760DC0
void PartyFollow::Update(void* partyObject)
{
    CCParty* party = static_cast<CCParty*>(partyObject);
    static float s_followMoveDistance = 1e-6f;
    if (party != 0) {
        unsigned int leaderId;
        if (g_clientExoApp == 0) {
            leaderId = 0xffffffff;
        } else {
            leaderId = g_clientExoApp->GetControlledCreatureId();
        }
        CCCreature* leader = g_clientExoApp->GetCreatureById(leaderId);
        if (leader != 0 && leader->IsDead() == 0) {
            leaderId = leader->CGameObject_data.Get();
            this->ResetCatchUp(party);
            if (g_clientExoApp->gameModeController->GetGameMode() == 0 ||
                g_clientExoApp->gameModeController->GetGameMode() == 1) {
                unsigned int activeCount = party->activePartyIds.size();
                unsigned int nonPartyFollowerCount = party->nonPartyFollowerIds.size();
                unsigned int total = nonPartyFollowerCount + activeCount;
                unsigned int i = 0;
                for (; i < total; i++) {
                    CCCreature* follower;
                    if (i < activeCount) follower = g_clientExoApp->GetCreatureById(party->activePartyIds[i]);
                    else follower = g_clientExoApp->GetCreatureById(party->nonPartyFollowerIds[i-activeCount]);
                    if (follower != 0 && follower->appearance != 0) {
                        SmartData::Attribute<unsigned int>* followerId = &follower->CGameObject_data;
                        if (followerId->Get() != leaderId) {
                            unsigned int followerObjectId = followerId->Get();
                            int slot = party->GetFollowerSlot(followerObjectId, leaderId);
                            if (party->ForScript_GetFollowPartyLeader(followerId->Get())
                                && !party->holdPositions.Get()
                                && this->ShouldMove(follower, leader, slot)
                                && slot < 0xb) {
                                CCCreature* movingLeader = leader;
                                struct {
                                    Math::Vector4f pos;
                                    __declspec(align(16)) Vector3 dir;
                                    Math::Vector4f jumpPosition;
                                    __declspec(align(16)) Vector3 facing;
                                } work;
                                Math::Vector4f& pos = work.pos;
                                WouldBeLocation(&pos.x, follower, movingLeader, slot, 0);
                                Vector3& dir = work.dir;
                                dir.x = movingLeader->orientation.x;
                                dir.y = movingLeader->orientation.y;
                                dir.z = movingLeader->orientation.z;
                                if (Math::Vector4f::Distance2D(&pos, &follower->position) > 1.0f) {
                                    if (this->LeaderPerceives(movingLeader, follower)) {
                                        this->SetCatchUp(movingLeader, follower);
                                        if (follower->GetCurrentCommandType() == 0x14) {
                                            Core::ListQueue<SubAction*>* commands = &follower->currentActionQueue->subActions;
                                            if (!commands->empty()) {
                                                SubAction* node = commands->front();
                                                CDataArrays* commandData = node->data;
                                                commandData->SetVector(0, &pos);
                                                commandData->SetVector(1, &pos);
                                                commandData->SetFlag(3, true);
                                                commandData->SetFlag(1, true);
                                                commandData->SetFlag(6, false);
                                                node->data = commandData;
                                            }
                                        } else {
                                            follower->ForScript_RemoveCommand(0x14);
                                            follower->QueueMoveToLocation(&pos, 1, s_followMoveDistance, 0, 0, 0, 0, 0, -1, 0, 1);
                                        }
                                    } else {
                                        int jumpArea = movingLeader->areaId;
                                        pos.v = *reinterpret_cast<__m128*>(WouldBeLocation(&work.jumpPosition.x, follower, movingLeader, slot, 1));
                                        follower->ForScript_ClearAllCommands(1, 0);
                                        follower->SetOrientation((const __m128*)Vector3::Normalized(&work.facing, &dir));
                                        follower->QueueJumpToLocation(&pos, static_cast<volatile int&>(jumpArea), 1, 1, 0);
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}
