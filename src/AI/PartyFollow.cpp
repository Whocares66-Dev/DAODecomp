#include "PartyFollow.h"
#include <math.h>
#include <xmmintrin.h>
#include "CCCreature.h"
#include "CCCombatData.h"
#include "CCArea.h"
#include "SmartData/Attribute.h"
#include "CCParty.h"
#include "CClientExoApp.h"
#include "Quaternion.h"
#include "CurrentActionQueue.h"
#include "GameModeController.h"
#include "Math/Vector3.h"
#include "MovementPath.h"
#include "SubAction.h"
#include "Command.h"

int g_debugPartyFollowFormation;

static __forceinline int FollowerArea(const CCCreature &follower)
{
    return follower.areaId;
}

static __forceinline __m128 SubtractVector(__m128 left, __m128 right)
{
    return _mm_sub_ps(left, right);
}

template __declspec(noinline) Command *&std::list<Command *>::front();
template __declspec(noinline) SubAction *&std::list<SubAction *>::front();

unsigned char __cdecl IsObjectOnScreen(CCObject *object, const Math::Vector4f *offset, int marginX, int marginY);

// FUNCTION: 0x00760460
void PartyFollow::SetCatchUp(CCCreature *leader, CCCreature *follower)
{
    CCCombatData *combatData = follower->combatData;
    if (combatData == 0 || combatData->combatState == 0)
    {
        Math::Vector4f d;
        d.v = _mm_sub_ps(leader->position.v, follower->position.v);
        float sum = d.y * d.y + d.x * d.x + d.z * d.z;
        float dist = (float)sqrt(sum);
        if (dist > 2.0f)
        {
            if (IsObjectOnScreen(follower, 0, 0, 0) == 0)
            {
                float t = (float)((double)dist - 2.0);
                follower->movementController.speedOffset = (float)((double)t / 2.5);
            }
        }
    }
}

// FUNCTION: 0x00760520
float PartyFollow::GetSlotLength(int slot)
{
    float result = 5.0f;
    if (slot < 11)
    {
        float *p = s_walkFormation[slot];
        Math::Vector4f pos;
        pos.x = p[0];
        pos.y = p[1];
        pos.z = p[2];
        Math::Vector4f zero;
        zero.x = 0.0f;
        zero.y = 0.0f;
        zero.z = 0.0f;
        Math::Vector4f d;
        *(__m128 *)&d = _mm_sub_ps(*(__m128 *)&zero, *(__m128 *)&pos);
        float sum = d.x * d.x + d.y * d.y + zero.z * zero.z;
        float len = (float)sqrt(sum);
        result = len;
    }
    return result;
}

// FUNCTION: 0x007605B0
void __cdecl PartyFollow::SlotLocation(unsigned int objectId, float *leaderPos, float *leaderDir, int slot,
                                       CCCreature *follower, CCArea *movement, float *out, char arrival)
{
    CCParty *party = g_clientExoApp->GetParty();
    if (party->formationSide == 0)
    {
        if (slot == 0)
        {
            slot = 1;
        }
        else if (slot == 1)
        {
            slot = 0;
        }
        else if (slot > 2)
        {
            if ((slot & 1) != 0)
            {
                slot = slot + 1;
            }
            else
            {
                slot = slot - 1;
            }
        }
    }
    float *p;
    if (arrival == 0)
    {
        switch (g_debugPartyFollowFormation)
        {
        case 1:
            *(Pathfinding::Vector4f *)out = ((PartyFollow *)s_formationTight1[slot])
                                                ->SlotOffsetLocation(*reinterpret_cast<Math::Vector4f *>(leaderPos),
                                                                     *reinterpret_cast<Math::Vector4f *>(leaderDir));
            break;
        case 2:
            *(Pathfinding::Vector4f *)out = ((PartyFollow *)s_formationTight2[slot])
                                                ->SlotOffsetLocation(*reinterpret_cast<Math::Vector4f *>(leaderPos),
                                                                     *reinterpret_cast<Math::Vector4f *>(leaderDir));
            break;
        case 3:
            *(Pathfinding::Vector4f *)out = ((PartyFollow *)s_formationTight3[slot])
                                                ->SlotOffsetLocation(*reinterpret_cast<Math::Vector4f *>(leaderPos),
                                                                     *reinterpret_cast<Math::Vector4f *>(leaderDir));
            break;
        case 4:
            *(Pathfinding::Vector4f *)out = ((PartyFollow *)s_arrivalFormation[slot])
                                                ->SlotOffsetLocation(*reinterpret_cast<Math::Vector4f *>(leaderPos),
                                                                     *reinterpret_cast<Math::Vector4f *>(leaderDir));
            break;
        default:
            *(Pathfinding::Vector4f *)out = ((PartyFollow *)s_walkFormation[slot])
                                                ->SlotOffsetLocation(*reinterpret_cast<Math::Vector4f *>(leaderPos),
                                                                     *reinterpret_cast<Math::Vector4f *>(leaderDir));
            break;
        }
    }
    else
    {
        *(Pathfinding::Vector4f *)out = ((PartyFollow *)s_arrivalFormation[slot])
                                            ->SlotOffsetLocation(*reinterpret_cast<Math::Vector4f *>(leaderPos),
                                                                 *reinterpret_cast<Math::Vector4f *>(leaderDir));
    }

    if (movement != 0)
    {
        CCCreature *f = follower;
        MovementPath *path = f->Movement();
        if (!path->IsFree(out, FollowerArea(*f), 0, 0))
        {
            __declspec(align(16)) Vector3 local60;
            __declspec(align(16)) Vector3 local50;
            local60.x = out[0];
            local60.y = out[1];
            local60.z = out[2];
            *reinterpret_cast<__m128 *>(&local50) =
                SubtractVector(*reinterpret_cast<__m128 *>(leaderPos), *reinterpret_cast<__m128 *>(out));
            movement->NearestFree(reinterpret_cast<Math::Vector4f *>(&local60),
                                  reinterpret_cast<Math::Vector4f *>(&local50), 2.0f, path, 0,
                                  reinterpret_cast<Math::Vector4f *>(out));
        }
        if (arrival != 0)
        {
            path->SetStart(movement->CGameObject_data.Get(), *reinterpret_cast<Math::Vector4f *>(out),
                           *reinterpret_cast<Math::Vector4f *>(leaderDir));
            path->SetGoal(movement->CGameObject_data.Get(), (Vector4f *)leaderPos, (Vector4f *)leaderDir);
            path->parameters->moverId = follower->CGameObject_data.Get();
            path->targetId = objectId;
            if (!path->Direct(1, 1))
            {
                CCCreature *c = g_clientExoApp->GetCreatureById(objectId);
                float fd = 0.0f;
                if (c != 0)
                {
                    double a1 = c->PersonalSpace();
                    double a2 = f->PersonalSpace();
                    fd = (float)(a2 + a1);
                }
                movement->GetSafeLocation(reinterpret_cast<Math::Vector4f *>(leaderPos), 5.0f, path, 1,
                                          reinterpret_cast<Math::Vector4f *>(out), false, 1, fd);
            }
        }
    }
}

// FUNCTION: 0x007607F0
PartyFollow::PartyFollow()
{
    for (unsigned int slot = 0; slot < 11; ++slot)
        slotLength[slot] = GetSlotLength(slot);
}

// FUNCTION: 0x00760810
float *PartyFollow::WouldBeLocation(float *out, void *followerObject, void *leaderObject, unsigned int slot,
                                    int arrival)
{
    CCCreature *follower = static_cast<CCCreature *>(followerObject);
    CCCreature *leader = static_cast<CCCreature *>(leaderObject);
    out[0] = leader->position.x;
    out[1] = leader->position.y;
    out[2] = leader->position.z;
    if (slot <= 10)
    {
        Math::Vector4f dir;
        Math::Vector4f pos;
        *(__m128 *)&dir = leader->movementController.movementDirection.v;
        pos.x = leader->position.x;
        pos.y = leader->position.y;
        pos.z = leader->position.z;
        float sum = dir.x * dir.x + dir.y * dir.y + dir.z * dir.z;
        float len = (float)sqrt(sum);
        static const double s_minUnitDirectionLength = 0.99f;
        if (len < s_minUnitDirectionLength)
        {
            *(__m128 *)&dir = leader->orientation.v;
        }
        unsigned int objectId = leader->CGameObject_data.Get();
        PartyFollow::SlotLocation(objectId, (float *)&pos, (float *)&dir, slot, follower, follower->GetArea(), out,
                                  arrival);
        return out;
    }
    leader->GetArea()->GetSafeLocation((const Math::Vector4f *)(out), 4.0f, follower->Movement(), 1,
                                       (Math::Vector4f *)(out), false, 1, 0.0f);
    return out;
}

// FUNCTION: 0x00760940
bool PartyFollow::LeaderPerceives(CCCreature *leader, CCCreature *follower)
{
    if (leader != 0 && follower != 0)
    {
        int key = follower->CGameObject_data.Get();
        if (!leader->perceivedIds.Contains(&key))
            return false;
    }
    return true;
}

// FUNCTION: 0x00760980
bool PartyFollow::ShouldMove(CCCreature *follower, CCCreature *leader, int slot)
{
    static float s_followSlack = 2.0f;
    // Keep the aligned geometry and the distance spill in a single local
    // workspace.
    struct
    {
        Math::Vector4f target;
        int pad[3];
        float distance;
        Math::Vector4f delta;
    } positions;
    Math::Vector4f &target = positions.target;
    Math::Vector4f &d = positions.delta;

    d.x = follower->position.x;
    d.y = follower->position.y;
    d.z = follower->position.z;
    target.x = leader->position.x;
    target.y = leader->position.y;
    target.z = leader->position.z;

    MovementPath *mv = leader->Movement();
    if (mv != 0)
    {
        if (static_cast<int>(mv->path->waypoints.size()) > 1)
        {
            if (leader->movementController.driven == 0)
            {
                int st = leader->movementController.state;
                if (st != 0 && st != 4)
                {
                    target.x = mv->goalPosition.x;
                    target.y = mv->goalPosition.y;
                    target.z = mv->goalPosition.z;
                }
            }
        }
    }

    const float *__restrict targetCoordinates = &target.x;
    d.v = _mm_sub_ps(d.v, _mm_load_ps(targetCoordinates));
    float zero = 0.0f;
    float sum = d.y * d.y + d.x * d.x + zero * zero;
    positions.distance = (float)sqrt(sum);

    float threshold = (follower->PersonalSpace() + this->slotLength[slot]) + s_followSlack;
    int lstate = leader->movementController.state;
    if (lstate == 0 || lstate == 4)
    {
        threshold = (float)(threshold + 2.0);
    }
    if (positions.distance < threshold)
    {
        return false;
    }

    bool move = true;
    int cmd = follower->GetCurrentCommandType();
    if (cmd == 0)
    {
        Command *const *e = &follower->commandQueue.front();
        if (*e != 0)
        {
            cmd = (*e)->type;
        }
    }
    if (leader->GetCurrentCommandType() == 0x26)
    {
        return false;
    }

    if (leader->areaId != follower->areaId)
    {
        move = false;
    }
    else if (leader->GetParty()->IsInParty(follower->CGameObject_data.Get()) == 1 &&
             leader->GetParty()->ForScript_GetFollowerState(follower->CGameObject_data.Get()) != 1 &&
             leader->GetParty()->ForScript_GetFollowerState(follower->CGameObject_data.Get()) != 7)
    {
        move = false;
    }
    else if (follower->IsDead() != 0)
    {
        move = false;
    }
    else
    {
        CCCombatData *combat = follower->combatData;
        if (combat->combatState != 0 || combat->attackTargetId != 0xffffffff)
        {
            move = false;
        }
        else if (cmd != 0)
        {
            if (cmd == 0x14)
            {
                CurrentActionQueue *rec = follower->currentActionQueue;
                if (!rec)
                    goto decided;
                Core::ListQueue<SubAction *> *actions = &rec->subActions;
                CDataArrays *arr;
                if (!actions->empty())
                {
                    SubAction *sub = actions->front();
                    arr = sub->data;
                    if (!arr)
                        goto decided;
                }
                else
                {
                    Command *command = follower->commandQueue.front();
                    if (!command)
                        goto decided;
                    arr = command->data;
                    if (!arr)
                        goto decided;
                }
                move = !arr->GetFlag(6);
            }
            else if (cmd != 0xe)
            {
                move = false;
            }
        }
    }
decided:
    if (!move && !leader->IsInCombat() && !follower->IsInCombat() && follower->IsDead() == 0 &&
        !LeaderPerceives(leader, follower))
    {
        move = true;
    }
    return move;
}

// FUNCTION: 0x00760C60
void PartyFollow::ResetCatchUp(CCParty *party)
{
    ECBase::ECDynArray<unsigned int> a(0);
    a = party->activePartyIds;
    ECBase::ECDynArray<unsigned int> b(0);
    b = party->nonPartyFollowerIds;

    unsigned n = a.size();
    unsigned total = n + b.size();
    for (unsigned i = 0; i < total; ++i)
    {
        CCCreature *c;
        if (i < n)
            c = g_clientExoApp->GetCreatureById(a[i]);
        else
            c = g_clientExoApp->GetCreatureById(b[i - n]);
        if (c)
            c->movementController.speedOffset = 0.0f;
    }
}

// FUNCTION: 0x00760DC0
void PartyFollow::Update(void *partyObject)
{
    CCParty *party = static_cast<CCParty *>(partyObject);
    static const float s_followMoveDistance = 1e-6f;
    if (party != 0)
    {
        unsigned int leaderId;
        if (g_clientExoApp == 0)
        {
            leaderId = 0xffffffff;
        }
        else
        {
            leaderId = g_clientExoApp->GetControlledCreatureId();
        }
        CCCreature *leader = g_clientExoApp->GetCreatureById(leaderId);
        if (leader != 0 && leader->IsDead() == 0)
        {
            leaderId = leader->CGameObject_data.Get();
            this->ResetCatchUp(party);
            if (g_clientExoApp->gameModeController->GetGameMode() == 0 ||
                g_clientExoApp->gameModeController->GetGameMode() == 1)
            {
                unsigned int activeCount = party->activePartyIds.size();
                unsigned int nonPartyFollowerCount = party->nonPartyFollowerIds.size();
                unsigned int total = nonPartyFollowerCount + activeCount;
                unsigned int i = 0;
                for (; i < total; i++)
                {
                    CCCreature *follower;
                    if (i < activeCount)
                        follower = g_clientExoApp->GetCreatureById(party->activePartyIds[i]);
                    else
                        follower = g_clientExoApp->GetCreatureById(party->nonPartyFollowerIds[i - activeCount]);
                    if (follower != 0 && follower->appearance != 0)
                    {
                        SmartData::Attribute<unsigned int> *followerId = &follower->CGameObject_data;
                        if (followerId->Get() != leaderId)
                        {
                            unsigned int followerObjectId = followerId->Get();
                            int slot = party->GetFollowerSlot(followerObjectId, leaderId);
                            if (party->ForScript_GetFollowPartyLeader(followerId->Get()) &&
                                !party->holdPositions.Get() && this->ShouldMove(follower, leader, slot) && slot < 0xb)
                            {
                                CCCreature *movingLeader = leader;
                                struct
                                {
                                    Math::Vector4f pos;
                                    __declspec(align(16)) Vector3 dir;
                                    Math::Vector4f jumpPosition;
                                    __declspec(align(16)) Vector3 facing;
                                } work;
                                Math::Vector4f &pos = work.pos;
                                WouldBeLocation(&pos.x, follower, movingLeader, slot, 0);
                                Vector3 &dir = work.dir;
                                dir.x = movingLeader->orientation.x;
                                dir.y = movingLeader->orientation.y;
                                dir.z = movingLeader->orientation.z;
                                if (Math::Vector4f::Distance2D(&pos, &follower->position) > 1.0f)
                                {
                                    if (this->LeaderPerceives(movingLeader, follower))
                                    {
                                        this->SetCatchUp(movingLeader, follower);
                                        if (follower->GetCurrentCommandType() == 0x14)
                                        {
                                            Core::ListQueue<SubAction *> *commands =
                                                &follower->currentActionQueue->subActions;
                                            if (!commands->empty())
                                            {
                                                SubAction *node = commands->front();
                                                CDataArrays *commandData = node->data;
                                                commandData->SetVector(0, &pos);
                                                commandData->SetVector(1, &pos);
                                                commandData->SetFlag(3, true);
                                                commandData->SetFlag(1, true);
                                                commandData->SetFlag(6, false);
                                                node->data = commandData;
                                            }
                                        }
                                        else
                                        {
                                            follower->ForScript_RemoveCommand(0x14);
                                            follower->QueueMoveToLocation(&pos, 1, s_followMoveDistance, 0, 0, 0, 0, 0,
                                                                          -1, 0, 1);
                                        }
                                    }
                                    else
                                    {
                                        int jumpArea = movingLeader->areaId;
                                        pos.v = *reinterpret_cast<__m128 *>(
                                            WouldBeLocation(&work.jumpPosition.x, follower, movingLeader, slot, 1));
                                        follower->ForScript_ClearAllCommands(1, 0);
                                        follower->SetOrientation(
                                            (const __m128 *)Vector3::Normalized(&work.facing, &dir));
                                        follower->QueueJumpToLocation(&pos, static_cast<volatile int &>(jumpArea), 1, 1,
                                                                      0);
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

// FUNCTION: 0x00A38A40
Math::Vector4f PartyFollow::SlotOffsetLocation(const Math::Vector4f &leaderPos, const Math::Vector4f &leaderDir)
{
    Math::Vector4f result;
    Math::Vector4f *out = &result;
    out->x = leaderPos.x;
    out->y = leaderPos.y;
    out->z = leaderPos.z;
    Math::Vector4f rot;
    Math::Vector4f nrm;
    Math::Vector4f buf;
    buf.x = slotLength[0];
    buf.y = slotLength[1];
    buf.z = slotLength[2];
    Quaternion::RotateVector(
        (Vector3 *)&rot,
        Quaternion::FromYawPitchRoll((Quaternion *)&buf,
                                     Vector3::ToAngle(*reinterpret_cast<const Vector3 *>(&leaderDir)), 0.0f, 0.0f),
        Vector3::Normalized((Vector3 *)&nrm, (Vector3 *)&buf));
    buf.x = slotLength[0];
    buf.y = slotLength[1];
    buf.z = slotLength[2];
    float sum = buf.x * buf.x + buf.y * buf.y + buf.z * buf.z;
    float len = (float)sqrt(sum);
    __m128 o = *reinterpret_cast<__m128 *>(out);
    buf.x = rot.x * len;
    buf.y = rot.y * len;
    buf.z = rot.z * len;
    *reinterpret_cast<__m128 *>(out) = _mm_add_ps(o, *reinterpret_cast<__m128 *>(&buf));
    return result;
}

PartyFollow::~PartyFollow()
{
}

float PartyFollow::s_walkFormation[11][4] = {
    {-1.5f, -1.0f, 0.0f, 0.0f}, {1.5f, -1.0f, 0.0f, 0.0f},  {0.0f, -2.5f, 0.0f, 0.0f}, {-1.5f, -4.0f, 0.0f, 0.0f},
    {1.5f, -4.0f, 0.0f, 0.0f},  {-3.0f, -2.0f, 0.0f, 0.0f}, {3.0f, -2.0f, 0.0f, 0.0f}, {-1.0f, -3.0f, 0.0f, 0.0f},
    {1.0f, -3.0f, 0.0f, 0.0f},  {-3.5f, -1.0f, 0.0f, 0.0f}, {3.5f, -1.0f, 0.0f, 0.0f}};
float PartyFollow::s_arrivalFormation[11][4] = {
    {-1.0f, -0.5f, 0.0f, 0.0f}, {1.0f, -0.5f, 0.0f, 0.0f},  {0.0f, -1.0f, 0.0f, 0.0f}, {-2.0f, -1.0f, 0.0f, 0.0f},
    {2.0f, -1.0f, 0.0f, 0.0f},  {-3.0f, -1.0f, 0.0f, 0.0f}, {3.0f, -1.0f, 0.0f, 0.0f}, {-1.0f, -2.0f, 0.0f, 0.0f},
    {1.0f, -2.0f, 0.0f, 0.0f},  {-3.0f, -2.0f, 0.0f, 0.0f}, {3.0f, -2.0f, 0.0f, 0.0f}};
float PartyFollow::s_formationTight1[11][4] = {
    {-1.38f, -0.88f, 0.0f, 0.0f}, {1.38f, -0.88f, 0.0f, 0.0f}, {0.0f, -2.13f, 0.0f, 0.0f},
    {-1.63f, -3.25f, 0.0f, 0.0f}, {1.63f, -3.25f, 0.0f, 0.0f}, {-3.0f, -1.75f, 0.0f, 0.0f},
    {3.0f, -1.75f, 0.0f, 0.0f},   {-1.0f, -2.75f, 0.0f, 0.0f}, {1.0f, -2.75f, 0.0f, 0.0f},
    {-3.38f, -1.25f, 0.0f, 0.0f}, {3.38f, -1.25f, 0.0f, 0.0f}};
float PartyFollow::s_formationTight2[11][4] = {
    {-1.25f, -0.75f, 0.0f, 0.0f}, {1.25f, -0.75f, 0.0f, 0.0f}, {0.0f, -1.75f, 0.0f, 0.0f}, {-1.75f, -2.5f, 0.0f, 0.0f},
    {1.75f, -2.5f, 0.0f, 0.0f},   {-3.0f, -1.5f, 0.0f, 0.0f},  {3.0f, -1.5f, 0.0f, 0.0f},  {-1.0f, -2.5f, 0.0f, 0.0f},
    {1.0f, -2.5f, 0.0f, 0.0f},    {-3.25f, -1.5f, 0.0f, 0.0f}, {3.25f, -1.5f, 0.0f, 0.0f}};
float PartyFollow::s_formationTight3[11][4] = {
    {-1.13f, -0.63f, 0.0f, 0.0f}, {1.13f, -0.63f, 0.0f, 0.0f}, {0.0f, -1.38f, 0.0f, 0.0f},
    {-1.88f, -1.75f, 0.0f, 0.0f}, {1.88f, -1.75f, 0.0f, 0.0f}, {-3.0f, -1.25f, 0.0f, 0.0f},
    {3.0f, -1.25f, 0.0f, 0.0f},   {-1.0f, -2.25f, 0.0f, 0.0f}, {1.0f, -2.25f, 0.0f, 0.0f},
    {-3.13f, -1.75f, 0.0f, 0.0f}, {3.13f, -1.75f, 0.0f, 0.0f}};
