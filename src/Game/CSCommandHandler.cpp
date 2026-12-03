#include "ECBase/ECDynArray.h"
template __declspec(noinline) __declspec(nothrow) void std::vector<int>::_Tidy();
template <> inline ECBase::ECDynArray<int>::~ECDynArray()
{
}
#include "CSCommandHandler.h"
#include "CRules.h"
#include "CCObject.h"
#include "CCCreature.h"
#include "CCPlaceable.h"
#include "CCItem.h"
#include "CCArea.h"
#include "CCParty.h"
#include "CCCombatData.h"
#include "CClientExoApp.h"
#include "CDataArrays.h"
#include "CScriptEvent.h"
#include "Command.h"
#include "CurrentActionQueue.h"
#include "AIMaster.h"
#include "AnimBase.h"
#include "AttackRecord.h"
#include "CastRecord.h"
#include "EffectList.h"
#include "EffectMatcherVector.h"
#include "EffectsHolder.h"
#include "SEffectsHolder.h"
#include "Equipment.h"
#include "SlotItemLocation.h"
#include "GroupHostility.h"
#include "GdaTables.h"
#include "LookAt.h"
#include "CProjectileManager.h"
#include "MovementController.h"
#include "GameModeController.h"
#include "CameraControllerExplore.h"
#include <ostream>
#include "WideStringStream.h"
#include "Stub.h"
#include "Math/Vector3.h"
#include "Math/Vector4f.h"
#include "Game/ScriptConstants.h"

extern CRules *g_rules;

WideStringStream &__cdecl operator<<(WideStringStream &stream, const Vector3 &position);

int __cdecl GetAbilityType(unsigned int ability, int hint);
namespace FormPackage
{
void __cdecl ReleaseForAbility(int ability);
}

static __forceinline CDataArrays *CommandData(Command *c)
{
    return c->data;
}
static __forceinline CurrentActionQueue *GetCurrentActionQueue(CCObject *o)
{
    return o->currentActionQueue;
}
static __forceinline void ClearCurrentActionQueue(CurrentActionQueue *q)
{
    q->command = 0;
}
static __forceinline void SetVector3(Vector3 &v, float a, float b, float c)
{
    v.x = a;
    v.y = b;
    v.z = c;
}
static __forceinline void SetAttackDuration(CCCombatData *d, int duration)
{
    d->attackDuration = duration;
}
static __forceinline void SetAimLoopDuration(CCCombatData *d, int duration)
{
    d->aimLoopDuration = duration;
}
void Command::SetSequence(unsigned short s)
{
    sequence = s;
}

// FUNCTION: 0x00742CE0 CCommandController::~CCommandController
// FUNCTION: 0x00742190
int CSCommandHandler::End(void *object, void *command, int result, int extra)
{
    unsigned int idx = 0;
    if (command != 0)
    {
        idx = ((Command *)command)->type;
    }
    endImmediate = extra;
    endResult = result;
    if (endHandlers[idx] != 0)
    {
        return (this->*endHandlers[idx])((Command *)command, (CCObject *)object);
    }
    return 0;
}

// FUNCTION: 0x007421E0
int CSCommandHandler::ExamineStart(Command *command, CCObject *object)
{
    object->GetCreature();
    return 1;
}

// FUNCTION: 0x00742200
int CSCommandHandler::TurnStart(Command *command, CCObject *object)
{
    CDataArrays *p = new CDataArrays(*CommandData(command));
    object->AddSubAction(0x2a, (int)p, 0, 0, 0);
    return 1;
}

// FUNCTION: 0x00742280
int CSCommandHandler::DropItemStart(Command *command, CCObject *object)
{
    CCObject *o = object->GetCreature();
    if (o != 0)
    {
        CDataArrays *d = new CDataArrays();
        CDataArrays *src = command->data;
        d->SetVector(0, (Math::Vector4f *)&src->GetVector(0)->x);
        o->AddSubAction(0xe, (int)d, 0, 0, 0);

        d = new CDataArrays();
        src = command->data;
        d->SetVector(0, (Math::Vector4f *)&src->GetVector(0)->x);
        o->AddSubAction(0x28, (int)d, 0, 0, 0);

        CDataArrays *b = new CDataArrays(*CommandData(command));
        o->AddSubAction(0x11, (int)b, 0, 0, 0);
    }
    return 1;
}

// FUNCTION: 0x007423C0
int CSCommandHandler::PickupItemStart(Command *command, CCObject *object)
{
    CCObject *o = object->GetCreature();
    if (o != 0)
    {
        CDataArrays *d = new CDataArrays();
        CDataArrays *src = command->data;
        d->SetVector(0, (Math::Vector4f *)&src->GetVector(0)->x);
        o->AddSubAction(0xe, (int)d, 0, 0, 0);

        d = new CDataArrays();
        src = command->data;
        d->SetVector(0, (Math::Vector4f *)&src->GetVector(0)->x);
        o->AddSubAction(0x28, (int)d, 0, 0, 0);

        CDataArrays *b = new CDataArrays(*CommandData(command));
        o->AddSubAction(0x12, (int)b, 0, 0, 0);
    }
    return 1;
}

// FUNCTION: 0x00742500
int CSCommandHandler::ForceFollowObjectStart(Command *command, CCObject *object)
{
    if (object != 0)
    {
        CDataArrays *b = new CDataArrays(*CommandData(command));
        object->AddSubAction(0x1b, (int)b, 0, 0, 0);
        return 1;
    }
    return 0;
}

// FUNCTION: 0x007425A0
int CSCommandHandler::DefaultStart(Command *command, CCObject *object)
{
    return object != 0;
}

// FUNCTION: 0x007425B0
int CSCommandHandler::DoFunctionStart(Command *command, CCObject *object)
{
    CDataArrays *pv = 0;
    if (object != 0)
    {
        pv = new CDataArrays(*CommandData(command));
        object->AddSubAction(0x1d, (int)pv, 0, 0, 0);
    }
    return 1;
}

// FUNCTION: 0x00742640
int CSCommandHandler::DoEventStart(Command *command, CCObject *object)
{
    CDataArrays *pv = 0;
    if (object != 0)
    {
        pv = new CDataArrays(*CommandData(command));
        object->AddSubAction(0x31, (int)pv, 0, 0, 0);
    }
    return 1;
}

// FUNCTION: 0x007426D0
int CSCommandHandler::JumpToObjectStart(Command *command, CCObject *object)
{
    if (object != 0)
    {
        CDataArrays *b = new CDataArrays(*CommandData(command));
        object->AddSubAction(0x20, (int)b, 0, 0, 0);
        return 1;
    }
    return 0;
}

// FUNCTION: 0x00742770
int CSCommandHandler::JumpToLocationStart(Command *command, CCObject *object)
{
    if (object != 0)
    {
        CDataArrays *b = new CDataArrays(*CommandData(command));
        object->AddSubAction(0x21, (int)b, 0, 0, 0);
        return 1;
    }
    return 0;
}

// FUNCTION: 0x00742810
int CSCommandHandler::SpeakStringStart(Command *command, CCObject *object)
{
    if (object != 0)
    {
        CDataArrays *b = new CDataArrays(*CommandData(command));
        object->AddSubAction(0x22, (int)b, 0, 0, 0);
        return 1;
    }
    return 0;
}

// FUNCTION: 0x007428B0
int CSCommandHandler::SpeakStrrefStart(Command *command, CCObject *object)
{
    if (object != 0)
    {
        CDataArrays *b = new CDataArrays(*CommandData(command));
        object->AddSubAction(0x23, (int)b, 0, 0, 0);
        return 1;
    }
    return 0;
}

// FUNCTION: 0x00742950
int CSCommandHandler::WaitStart(Command *command, CCObject *object)
{
    if (object != 0)
    {
        CDataArrays *b = new CDataArrays(*CommandData(command));
        object->AddSubAction(0x24, (int)b, 0, 0, 0);
        return 1;
    }
    return 0;
}

// FUNCTION: 0x007429F0
int CSCommandHandler::SheathingStart(Command *command, CCObject *object)
{
    CDataArrays *a = new CDataArrays();
    int v = command->data->GetInteger(1);
    a->SetInteger(0, v);
    object->AddSubAction(0x24, (int)a, 0, 0, 0);
    CDataArrays *b = new CDataArrays(*(CDataArrays *)(command = (Command *)command->data));
    object->AddSubAction(0x30, (int)b, 0, 1, 0);
    return 1;
}

// FUNCTION: 0x00742AD0
int CSCommandHandler::PlaySoundStart(Command *command, CCObject *object)
{
    if (object != 0)
    {
        CDataArrays *b = new CDataArrays(*CommandData(command));
        object->AddSubAction(0x26, (int)b, 0, 0, 0);
        return 1;
    }
    return 0;
}

// FUNCTION: 0x00742B70
int CSCommandHandler::ExecuteEffectStart(Command *command, CCObject *object)
{
    if (object->GetCreature() != 0 && command != 0)
    {
        CDataArrays *q = new CDataArrays(*CommandData(command));
        q->SetInteger(0, 0);
        object->AddSubAction(0x33, (int)q, 0, 0, 0);
        return 1;
    }
    return 0;
}

// FUNCTION: 0x00742C30
int CSCommandHandler::FlyStart(Command *command, CCObject *object)
{
    if (object->GetCreature() != 0)
    {
        CDataArrays *b = new CDataArrays(*CommandData(command));
        object->AddSubAction(0x2f, (int)b, 0, 0, 0);
        return 1;
    }
    return 0;
}

// FUNCTION: 0x00742DA0
int CSCommandHandler::Start(void *object, void *command)
{
    if (command != 0 && object != 0)
    {
        unsigned int idx = ((Command *)command)->type;
        if (startHandlers[idx] != 0)
        {
            CCObject *obj = (CCObject *)object;
            if (obj->currentActionQueue != 0)
            {
                obj->currentActionQueue->command = (Command *)command;
            }
            obj->OnCommandStarted(((Command *)command)->type);
            return (this->*startHandlers[idx])((Command *)command, obj);
        }
    }
    return 0;
}

// FUNCTION: 0x00742E00
bool CSCommandHandler::IsValidAbilityTarget(int userId, int targetId, char flags)
{
    if ((flags & 0x20) != 0 && targetId == -1)
    {
        return true;
    }
    CCObject *obj = g_clientExoApp->GetObjectById(targetId);
    if (obj == 0)
    {
        return false;
    }
    int t = obj->typeId;
    if (t == 6)
    {
        if (userId == targetId)
        {
            if ((flags & 1) == 0)
            {
                return false;
            }
        }
        else
        {
            CCCreature *o2 = obj->GetCreature();
            int r = o2->GetHealth();
            if (r == 0)
            {
                if ((flags & 0x40) == 0)
                {
                    return false;
                }
            }
            else
            {
                int h = g_clientExoApp->groupHostility->ForScript_IsObjectHostile(targetId, userId);
                if (h == 0)
                {
                    if ((flags & 2) == 0)
                    {
                        return false;
                    }
                }
                else
                {
                    if (g_clientExoApp->GetParty()->IsInParty(userId) == 1 &&
                        g_clientExoApp->GetParty()->IsInParty(targetId) == 1)
                    {
                        if (!(flags & 0x80))
                        {
                            return false;
                        }
                    }
                    else
                    {
                        h = g_clientExoApp->groupHostility->ForScript_IsObjectHostile(targetId, userId);
                        if (h != 0 && (flags & 4) == 0)
                        {
                            return false;
                        }
                    }
                }
            }
        }
    }
    else if (t == 10)
    {
        if ((flags & 8) == 0)
        {
            return false;
        }
    }
    else if (t == 12 && (flags & 0x10) == 0)
    {
        return false;
    }
    return true;
}

// FUNCTION: 0x00742F20
int CSCommandHandler::GetAbilityAutoDraw(CCCreature *creature, int ability)
{
    int out[2] = {0, 0};
    Equipment *h = creature->equipment.Get();
    CCItem *iVar1 = h->slots.ItemIn(0);
    if (iVar1 != 0)
    {
        g_rules->GetInt(6, iVar1->baseItemRow, 0x12a02374, &out[1]);
    }
    if (out[1] == 5)
    {
        creature = 0;
        g_rules->GetInt(1, ability, 0xe1a8f4ea, (int *)&creature);
        if (creature == (CCCreature *)2)
        {
            return 1;
        }
    }
    else
    {
        g_rules->GetInt(1, ability, 0xe35112c1, &out[0]);
    }
    return out[0];
}

// FUNCTION: 0x00742FD0
int CSCommandHandler::AttackStart(Command *command, CCObject *object)
{
    CCCreature *self = object->GetCreature();
    if (self != 0)
    {
        unsigned int id = command->data->GetObject(0);
        CCObject *target = g_clientExoApp->GetObjectById(id);
        if (target != 0)
        {
            self->combatData->attackTargetId = id;
            float f = command->data->GetFloat(5);
            int ranged = self->HasRangedWeapon();
            if (ranged == 1)
            {
                float reach = 65505.0f;
                Equipment *p = self->equipment.Get();
                CCItem *item = p->slots.ItemIn(0);
                if (item != 0)
                {
                    unsigned short row = item->baseItemRow;
                    g_rules->GetFloat(6, row, 0x81f2a384, &reach);
                }
                reach = self->ClampReach60(reach);
                float pers = CCObject::PersonalSpaces((int *)self, (int *)target);
                CDataArrays *a = new CDataArrays();
                a->SetObject(0, id);
                a->SetFloat(0, reach);
                a->SetFloat(1, pers);
                a->SetFlag(7, 1);
                a->SetInteger(2, 1);
                a->SetFloat(5, f);
                self->AddSubAction(0xf, (int)a, 0, 0, 0);
            }
            else
            {
                CDataArrays *p = new CDataArrays();
                p->SetObject(0, id);
                p->SetFloat(1, 0.0f);
                p->SetFloat(0, 0.0f);
                p->SetFloat(3, self->PersonalSpace());
                p->SetFlag(1, 1);
                p->SetInteger(2, 1);
                p->SetFloat(5, f);
                self->AddSubAction(4, (int)p, 0, 0, 0);
            }
            CDataArrays *b = new CDataArrays(*CommandData(command));
            b->SetInteger(0, command->type);
            b->SetInteger(1, ranged);
            b->SetInteger(2, CommandData(command)->GetInteger(2));
            b->SetObject(0, id);
            self->AddSubAction(0x32, (int)b, 0, 0, 0);
            return 1;
        }
    }
    return 0;
}

// FUNCTION: 0x00743290
int CSCommandHandler::GiveItemStart(Command *command, CCObject *object)
{
    CDataArrays *p = 0;
    CDataArrays *b = 0;
    if (object != 0)
    {
        if (object->objectType == 6)
        {
            p = new CDataArrays();
            p->SetObject(0, command->data->GetObject(1));
            p->SetFloat(1, 0.0f);
            p->SetFloat(0, 0.1f);
            p->SetFloat(3, 0.5f);
            object->AddSubAction(4, (int)p, 0, 0, 0);
            p = new CDataArrays();
            p->SetObject(0, command->data->GetObject(1));
            object->AddSubAction(0x27, (int)p, 0, 0, 0);
        }
        b = new CDataArrays(*(CDataArrays *)(command = (Command *)command->data));
        object->AddSubAction(0x1e, (int)b, 0, 0, 0);
        return 1;
    }
    return 0;
}

// FUNCTION: 0x00743420
int CSCommandHandler::TakeItemStart(Command *command, CCObject *object)
{
    CDataArrays *p = 0;
    if (object != 0)
    {
        if (object->objectType == 6)
        {
            p = new CDataArrays();
            p->SetObject(0, command->data->GetObject(0));
            object->AddSubAction(0xf, (int)p, 0, 0, 0);
            p = new CDataArrays();
            p->SetObject(0, command->data->GetObject(0));
            object->AddSubAction(0x27, (int)p, 0, 0, 0);
        }
        p = new CDataArrays(*(CDataArrays *)(command = (Command *)command->data));
        object->AddSubAction(0x1f, (int)p, 0, 0, 0);
        return 1;
    }
    return 0;
}

// FUNCTION: 0x00743570
int CSCommandHandler::SwitchWeaponSetsStart(Command *command, CCObject *object)
{
    CCCreature *creature = object->GetCreature();
    if (creature != 0)
    {
        CDataArrays *arr = new CDataArrays();
        int v = command->data->GetInteger(0);
        arr->SetInteger(0, v);
        object->AddSubAction(0x16, (int)arr, 0, 1, 0);
        if (creature->combatData->WeaponsDrawn() == 1)
        {
            CDataArrays *arr2 = new CDataArrays();
            arr2->SetInteger(0, 1);
            creature->AddSubAction(0x30, (int)arr2, 0, 1, 0);
        }
        return 1;
    }
    return 0;
}

// FUNCTION: 0x00743690
int CSCommandHandler::InteractStart(Command *command, CCObject *volatile ownerArg)
{
    CDataArrays *data = 0;
    CCObject *object = ownerArg;

    if (object == 0 || command == 0)
    {
        return 0;
    }
    data = command->data;
    if (data == 0)
    {
        return 0;
    }
    if (!data->GetFlag(1))
    {
        CClientExoApp *app = g_clientExoApp;
        unsigned int id = data->GetObject(0);
        CCPlaceable *pl = app->GetPlaceableById(id);
        Math::Vector4f position, facing;
        position.x = 0.0f;
        position.y = 0.0f;
        position.z = 0.0f;
        facing.x = 0.0f;
        facing.y = 0.0f;
        facing.z = 0.0f;
        bool placed = false;
        if (pl != 0)
        {
            int row = data->GetInteger(0);
            placed =
                GdaTables::ComputeSyncPlacement(0x7b, row, &pl->position.x, &pl->orientation.x, &position.x, &facing.x);
        }
        if (placed)
        {
            float distance = Math::Vector4f::Distance2D(&position, &object->position);
            if ((double)distance > (double)object->PersonalSpace())
            {
                CDataArrays *a = new CDataArrays();
                a->SetFloat(0, 0.1f);
                a->SetFloat(1, 0.0f);
                a->SetVector(0, &position);
                object->AddSubAction(0x0e, (int)a, 0, 0, 0);
                CDataArrays *b = new CDataArrays();
                b->SetVector(0, &facing);
                object->AddSubAction(0x2a, (int)b, 0, 0, 0);
            }
            goto copyAction;
        }
        {
            CDataArrays *c = new CDataArrays();
            c->SetFloat(0, 0.1f);
            c->SetFloat(1, 0.0f);
            c->SetObject(0, data->GetObject(0));
            object->AddSubAction(0x0f, (int)c, 0, 0, 0);
            CDataArrays *dd = new CDataArrays();
            dd->SetObject(0, command->data->GetObject(0));
            object->AddSubAction(0x27, (int)dd, 0, 0, 0);
        }
    }
copyAction: {
    CDataArrays *e = new CDataArrays(*data);
    object->AddSubAction(0x35, (int)e, 0, 0, 0);
}
    return 1;
}

// FUNCTION: 0x00743DD0
void CSCommandHandler::SendCommandComplete(Command *command, CCObject *object)
{
    if (object != 0)
    {
        SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                             SmartData::ObserverNotification> *attr = &object->CGameObject_data;
        unsigned int creator = attr->Get();
        Command *src = command;
        CDataArrays *integers = src->data;
        int obj = -1;
        if (integers != 0)
        {
            obj = integers->GetObject(0);
        }
        command = (Command *)new CScriptEvent();
        ((CScriptEvent *)command)->type = ScriptConst::EVENT_TYPE_COMMAND_COMPLETE;
        ((CScriptEvent *)command)->creator = creator;
        ((CDataArrays *)command)->SetObject(0, creator);
        ((CDataArrays *)command)->SetObject(1, obj);
        ((CDataArrays *)command)->SetInteger(0, src->type);
        ((CDataArrays *)command)->SetInteger(1, endResult);
        if (src->type == ScriptConst::COMMAND_TYPE_USE_ABILITY)
        {
            ((CDataArrays *)command)->SetInteger(2, integers->GetInteger(0));
        }
        if (endResult == ScriptConst::COMMAND_FAILED_PATH_ACTION_REQUIRED)
        {
            CCCreature *c = object->GetCreature();
            if (c != 0)
            {
                ((CDataArrays *)command)->SetObject(2, c->PathBlocker());
            }
        }
        if (endImmediate == 1)
        {
            object->RunEventScript(*(CScriptEvent **)&command);
        }
        else
        {
            g_clientExoApp->aiMaster->AddEventDeltaTime(0, 0, attr->Get(), attr->Get(), 10, (int)command);
        }
    }
}

#include <CSCommandHandler.h>
#include <Command.h>
#include <CCCreature.h>
#include <CCCreatureStats.h>
#include <CCItem.h>
#include <CCCombatData.h>
#include <CClientExoApp.h>
#include <CGameEffect.h>
#include <GdaTables.h>
#include <Math/Vector4f.h>

extern CRules *g_rules;

// FUNCTION: 0x00743F50
int CSCommandHandler::UseAbilityStart(Command *command, CCObject *object)
{
    struct
    {
        int effectType, type, flags, loopRow, reach, animation;
    } values;
    if (!command || !object || object->ForScript_IsDead() == 1 || !object->GetCreature())
        return 0;
    CCCreature *creature = object->GetCreature();
    int ability = command->data->GetInteger(0);
    values.flags = -1;
    values.reach = -1;
    values.type = 0;
    if (!g_rules->GetInt(1, ability, 0xe1a8f4ea, &values.type) ||
        !g_rules->GetInt(1, ability, 0x0f642429, &values.flags) ||
        !g_rules->GetInt(1, ability, 0x81f2a384, &values.reach))
        return 0;
    int itemId = -1;
    CCCreatureStats *stats;
    int canUse;
    if (values.type == 4)
    {
        itemId = command->data->GetObject(1);
        if (itemId == -1)
        {
            ECBase::ECString tag(*command->data->GetString(0));
            CCItem *found = static_cast<CCItem *>(creature->FindAbilityItem(ability, &tag, false));
            if (!found)
                return 0;
            itemId = found->CGameObject_data.Get();
            command->data->SetObject(1, itemId);
        }
        CCItem *item = g_clientExoApp->GetItemById(itemId);
        if (!item)
            return 0;
        stats = creature->stats.Get();
        canUse = stats->CanUseAbility(ability, 0, reinterpret_cast<std::wstring *>(&item->tagText));
    }
    else
    {
        stats = creature->stats.Get();
        canUse = stats->CanUseAbility(ability, 0, 0);
    }
    if (!canUse)
        return 0;
    unsigned userId = creature->CGameObject_data.Get();
    int targetId = command->data->GetObject(0);
    CCObject *target = g_clientExoApp->GetObjectById(targetId);
    Math::Vector4f position(0.0f, 0.0f, 0.0f);
    if (targetId == -1 || !target)
    {
        position.v = command->data->GetVector(0)->v;
        targetId = -1;
    }
    else
        position.v = target->position.v;
    if (!IsValidAbilityTarget(userId, targetId, values.flags))
        return 0;
    if (userId != targetId)
    {
        CCCombatData *combat = creature->combatData;
        combat->attackTargetId = targetId;
    }
    char ground = targetId == -1;
    int autoDraw;
    {
        ECBase::ECString description(ground ? "ground" : "valid target");
        autoDraw = GetAbilityAutoDraw(creature, ability);
        if (userId != targetId)
        {
            float moveSpeed;
            if (!(creature->GetDefaultEffectFlags() & 1))
            {
                moveSpeed = command->data->GetFloat(5);
                CDataArrays *movement;
                if (values.reach == 0)
                {
                    movement = new CDataArrays;
                    movement->SetFlag(1, 1);
                    movement->SetInteger(2, autoDraw);
                    movement->SetFloat(5, moveSpeed);
                    if (!ground)
                    {
                        movement->SetObject(0, targetId);
                        movement->SetFloat(1, 0.0f);
                        movement->SetFloat(0, 0.25f);
                        movement->SetFloat(3, creature->PersonalSpace());
                        creature->AddSubAction(4, reinterpret_cast<int>(movement), 0, 0, 0);
                    }
                    else
                    {
                        movement->SetVector(0, &position);
                        creature->AddSubAction(14, reinterpret_cast<int>(movement), 0, 0, 0);
                    }
                }
                else
                {
                    float distance = 0.0f;
                    g_rules->GetFloat(0x86, values.reach, 0x45bd822c, &distance);
                    distance = creature->ClampReach60(distance);
                    int ruleFlag = 0;
                    g_rules->GetInt(1, ability, 0x015032bb, &ruleFlag);
                    int flag = ruleFlag != 0;
                    movement = new CDataArrays;
                    movement->SetObject(0, targetId);
                    movement->SetFlag(1, 1);
                    movement->SetFloat(1, 0.0f);
                    movement->SetFloat(0, distance);
                    movement->SetFlag(7, flag);
                    movement->SetInteger(2, autoDraw);
                    movement->SetFloat(5, moveSpeed);
                    if (!ground)
                    {
                        unsigned int condition = ((unsigned)values.flags >> 6) & 1;
                        movement->SetFlag(13, condition);
                        movement->SetObject(0, targetId);
                        creature->AddSubAction(15, reinterpret_cast<int>(movement), 0, 0, 0);
                    }
                    else
                    {
                        movement->SetVector(0, &position);
                        creature->AddSubAction(14, reinterpret_cast<int>(movement), 0, 0, 0);
                    }
                }
            }
            if (!(creature->GetDefaultEffectFlags() & 2))
            {
                if (!ground)
                {
                    CDataArrays *data = new CDataArrays;
                    data->SetObject(0, targetId);
                    creature->AddSubAction(39, reinterpret_cast<int>(data), 0, 0, 0);
                }
                else
                {
                    CDataArrays *data = new CDataArrays;
                    data->SetVector(0, &position);
                    creature->AddSubAction(40, reinterpret_cast<int>(data), 0, 0, 0);
                }
            }
        }
        CDataArrays *source;
        CDataArrays *data = new CDataArrays(*(source = command->data));
        values.animation = 0;
        values.loopRow = 0;
        values.effectType = 0;
        bool ready = g_rules->GetInt(1, ability, 0x9abeaef1, &values.animation) &&
                     g_rules->GetInt(1, ability, 0x07f4f006, &values.loopRow) &&
                     g_rules->GetInt(1, ability, 0x2b6bdc9f, &values.effectType);
        if (!ready)
            return 0;
        if ((unsigned short)values.animation)
        {
            unsigned short anim = (unsigned short)values.animation;
            unsigned short transition = (unsigned short)GdaTables::GetAnimTransitionTo(anim);
            int animLength = object->AnimationLength(anim);
            int transitionLength = object->AnimationLength(transition);
            int duration = 0;
            if (object->IsAnimationLooping(transition))
            {
                int loops = 0;
                g_rules->GetInt(0x87, values.loopRow, 0x07f4f006, &loops);
                if (loops > 0)
                    duration = loops * transitionLength + animLength;
            }
            else
                transitionLength = 0;
            float requested;
            if ((requested = command->data->GetFloat(0)) > 0.0f)
                duration = animLength - (int)(requested * -1000.0);
            float speed = 1.0f;
            if (animLength > duration && transitionLength == 0 && duration > 0)
                speed = (float)animLength / (float)duration;
            if (values.effectType > 0)
            {
                CGameEffect *effect = new CGameEffect(4);
                effect->durationType = 2;
                effect->duration = (unsigned)((float)duration / speed);
                CGameEffect::SetCreatorFromObjectId(effect, object->CGameObject_data.Get());
                effect->abilityId = ability;
                effect->SetInteger(0, values.effectType);
                effect->engineParams.SetFlag(5, 1);
                effect->engineParams.SetInteger(5, 1);
                unsigned effectId = effect->id;
                data->SetInteger(3, effectId);
                object->AddEffect(effect);
            }
            data->SetInteger(4, duration);
            data->SetInteger(5, anim);
            data->SetFloat(0, speed);
        }
        data->SetInteger(0, command->type);
        data->SetInteger(1, ability);
        data->SetInteger(2, 4 << values.type);
        data->SetInteger(6, autoDraw);
        data->SetVector(0, &position);
        data->SetObject(0, targetId);
        data->SetObject(1, itemId);
        creature->AddSubAction(50, reinterpret_cast<int>(data), 0, 0, 0);
    }
    return 1;
}

// FUNCTION: 0x00744870
int CSCommandHandler::PlayAnimationStart(Command *command, CCObject *object)
{
    if (object != 0)
    {
        CDataArrays *anim = new CDataArrays();
        anim->SetInteger(0, command->data->GetInteger(0));
        anim->SetInteger(2, command->data->GetInteger(2));
        anim->SetInteger(4, command->data->GetInteger(4));
        anim->SetInteger(5, command->data->GetInteger(5));
        anim->SetInteger(7, command->data->GetInteger(7));
        anim->SetFloat(3, command->data->GetFloat(3));
        anim->SetFlag(4, command->data->GetFlag(4));
        unsigned char noFlag = command->data->GetFlag(7) == 0;
        object->AddSubAction(0x25, (int)anim, 0, noFlag, 0);
        int mode = command->data->GetInteger(1);
        ECBase::ECString name(*(ECBase::ECString *)command->data->GetString(0));
        if (name.size() != 0)
        {
            CDataArrays *second = new CDataArrays();
            second->SetString(0, &name);
            second->SetInteger(1, mode);
            if (mode == 0 || mode == 1)
            {
                object->AddSubAction(5, (int)second, 1, 0, 0);
            }
            else if (mode == 2)
            {
                object->AddSubAction(5, (int)second, 0, 0, 0);
            }
            else
            {
                delete second;
            }
        }
        return 1;
    }
    return 0;
}

// FUNCTION: 0x00745250
int CSCommandHandler::GetMovementMode(void *creature, unsigned int commandType)
{
    int mode = 0;
    if (movingCommandTypes.VectorContains(commandType))
    {
        CCCreature *c = (CCCreature *)creature;
        if (c->IsInCombat())
        {
            mode = 1;
        }
        else
        {
            unsigned char flag = c->combatData->templateWeaponsDrawn;
            mode = flag ? 1 : 2;
        }
    }
    return mode;
}

// FUNCTION: 0x00745630
int CSCommandHandler::MoveToLocationStart(Command *command, CCObject *object)
{
    CCObject *self = object->GetCreature();
    CDataArrays *arr = 0;
    if (self != 0)
    {
        CDataArrays *a = new CDataArrays();
        arr = a;
        int v = command->data->GetInteger(0);
        a->SetInteger(0, v);
        self->AddSubAction(0x24, (int)a, 0, 0, 0);

        CDataArrays *b = new CDataArrays(*command->data);
        unsigned int mt = command->type;
        int mode = GetMovementMode(self, mt);
        b->SetInteger(2, mode);
        self->AddSubAction(0x0e, (int)b, 0, 0, 0);

        CDataArrays *c = new CDataArrays();
        Math::Vector4f *vec = command->data->GetVector(1);
        c->SetVector(0, vec);
        self->AddSubAction(0x2a, (int)c, 0, 0, 0);

        if (command->data->GetFlag(10) != 0)
        {
            self->deactivationPending = 1;
        }
    }
    return 1;
}

// FUNCTION: 0x007457C0
int CSCommandHandler::MoveToPointsStart(Command *command, CCObject *object)
{
    CDataArrays *arr = 0;
    CCCreature *creature = object->GetCreature();
    if (creature != 0)
    {
        arr = new CDataArrays(*command->data);
        unsigned int t = command->type;
        int mode = GetMovementMode(creature, t);
        arr->SetInteger(2, mode);
        creature->AddSubAction(0x34, (int)arr, 0, 0, 0);
    }
    return 1;
}

// FUNCTION: 0x00745870
int CSCommandHandler::DriveStart(Command *command, CCObject *object)
{
    CCObject *obj = object->GetCreature();
    CDataArrays *arr = 0;
    if (obj != 0)
    {
        arr = new CDataArrays(*command->data);
        unsigned int type = command->type;
        int mode = GetMovementMode(obj, type);
        arr->SetInteger(2, mode);
        obj->AddSubAction(0x10, (int)arr, 0, 0, 0);
    }
    return 1;
}

// FUNCTION: 0x00745920
int CSCommandHandler::UseObjectStart(Command *command, CCObject *object)
{
    if (object != 0)
    {
        CCCreature *creature = object->GetCreature();
        if (creature != 0)
        {
            float f = object->PersonalSpace();
            int v = command->data->GetObject(0);
            CDataArrays *arr = new CDataArrays();
            arr->SetObject(0, v);
            arr->SetFlag(1, 1);
            arr->SetFlag(2, 1);
            arr->SetFloat(1, 0.0f);
            arr->SetFloat(0, 0.0f);
            arr->SetFloat(3, f);
            int mode = GetMovementMode(creature, command->type);
            arr->SetInteger(2, mode);
            creature->AddSubAction(4, (int)arr, 0, 0, 0);
        }
        // the original reuses the command's register for its data (ebp)
        CDataArrays *copy = new CDataArrays(*(CDataArrays *)(command = (Command *)command->data));
        object->AddSubAction(0x15, (int)copy, 0, 0, 0);
        return 1;
    }
    return 0;
}

// FUNCTION: 0x00745CC0
CSCommandHandler::~CSCommandHandler()
{
    if (startHandlers != 0)
    {
        operator delete(startHandlers);
        startHandlers = 0;
    }
    if (endHandlers != 0)
    {
        operator delete(endHandlers);
        endHandlers = 0;
    }
    pool.ReleaseAll();
}

namespace std
{
template __declspec(noinline) list<unsigned int>::size_type list<unsigned int>::size() const;
}

// FUNCTION: 0x00745D70
void CSCommandHandler::ReleaseLookAtAndProjectiles(CCCreature *creature)
{
    LookAt *lookAt = creature->GetLookAt();
    lookAt->shotLoaded = 0;
    std::list<unsigned int> *queue = creature->GetProjectileQueue();
    unsigned int i = 0;
    unsigned int n = queue->size();
    while (i < n)
    {
        unsigned int id = ((CCObject *)queue)->ListPopFront();
        void (CProjectileManager::*remove)(unsigned int) = &CProjectileManager::RemoveProjectile;
        (g_clientExoApp->projectileManager->*remove)(id);
        i = i + 1;
        n = queue->size();
    }
}

// FUNCTION: 0x00746840
CSCommandHandler::CSCommandHandler() : pool(0x20), movingCommandTypes(0), combatAnimTable()
{
    nextSequence = 1;
    endImmediate = 0;
}

// FUNCTION: 0x007468C0
Command *CSCommandHandler::NewCommand()
{
    Command *cmd = static_cast<CommandPool *>(&pool)->AllocateCommand();
    unsigned short seq = nextSequence;
    unsigned short use;
    if (seq > 0)
    {
        use = seq;
        nextSequence = seq + 1;
    }
    else
    {
        use = 1;
        nextSequence = use;
    }
    cmd->SetSequence(use);
    return cmd;
}

// FUNCTION: 0x00746900
int CSCommandHandler::EndShared(Command *command, CCObject *object)
{
    if (object == 0)
    {
        return 0;
    }
    WideStringStream ss;
    ss << "Server: Clearing Command (Generic)";
    object->DebugTraceByTag(0x20, object->tagText, ss.str());

    GetCurrentActionQueue(object)->ReleaseSubActions();
    ClearCurrentActionQueue(GetCurrentActionQueue(object));
    object->SetPreviousCommand(command);
    if (command->signalComplete != 0)
    {
        SendCommandComplete(command, object);
    }
    CCCreature *creature = object->GetCreature();
    if (creature != 0)
    {
        MovementController *const movement = &creature->movementController;
        if (!creature->movementController.driven)
        {
            movement->RequestStop();
            movement->moveTargetId = -1;
            movement->aimAtStrikePoint = false;
            SetVector3(movement->moveTargetPoint, 0.0f, 0.0f, 0.0f);
            movement->hasMoveTarget = false;
        }
        movement->SelectPrimaryPath();
        int targetId = CommandData(command)->GetObject(0);
        creature->ReleaseMeleeRingClaim(targetId);
        ReleaseLookAtAndProjectiles(creature);
        SetAttackDuration(creature->combatData, 0);
        SetAimLoopDuration(creature->combatData, 0);
        creature->ResumeLookAt();
        creature->ResetTwitchCountdown(0);
        AttackRecord *record = (AttackRecord *)creature->GetMainHandAttackRecord();
        record->result = 0;
        record->targetId = -1;
        record->effectId = -1;
        record = (AttackRecord *)creature->GetOffHandAttackRecord();
        record->result = 0;
        record->targetId = -1;
        record->effectId = -1;
        creature->GetCastRecord()->Reset();
        AnimBase *anim = static_cast<SEffectsHolder *>(creature)->GetAnimation();
        if (anim != 0)
        {
            anim->rootMotion.hasTargetPosition = 0;
            anim->rootMotion.hasTargetYaw = 0;
            anim->rootMotion.runWithoutClip = 0;
        }
    }
    ((Stub *)object)->NoOp();
    return 1;
}

// FUNCTION: 0x00746B30
int CSCommandHandler::AttackEnd(Command *command, CCObject *object)
{
    CCCreature *c = object->GetCreature();
    if (c != 0)
    {
        if (endResult != 1)
        {
            if (c->HasRangedWeapon() == 1)
            {
                c->Play(1, 1.0f, -2.0f, 1);
            }
        }
        c->ClearRootMotionFlags();
    }
    return EndShared(command, object);
}

// FUNCTION: 0x00746BA0
int CSCommandHandler::UseAbilityEnd(Command *command, CCObject *object)
{
    register CCCreature *creature = object->GetCreature();
    if (creature != 0)
    {
        int state = *(volatile int *)&endResult;
        if (state != 1)
        {
            unsigned int row = command->data->GetInteger(0);
            int vfx = 0;
            if (g_rules != 0)
            {
                g_rules->GetInt(1, row, 0x2b6bdc9f, &vfx);
                if (vfx != 0)
                {
                    EffectMatcherVector vec(0);
                    EffectMatcher m;
                    m.fn = (void *)EffectMatcher::AbilityIs;
                    m.arg = row;
                    m.flag = false;
                    vec.push_back(m);
                    m.arg = vfx;
                    m.fn = (void *)EffectMatcher::VfxIs;
                    m.flag = false;
                    vec.push_back(m);
                    static_cast<SEffectsHolder *>(object)->RemoveMatchingEffects(&vec, false);
                }
            }
            CastRecord *rec = creature->GetCastRecord();
            if (GetAbilityType(rec->ability, 0) == 4)
            {
                CCItem *item = g_clientExoApp->GetItemById(rec->itemId);
                if (item != 0)
                {
                    unsigned int v = creature->CGameObject_data.Get();
                    item->reservations.RemoveValue(v);
                }
            }
            object->Play(1, 1.0f, -2.0f, 1);
            FormPackage::ReleaseForAbility(row);
        }
        if (creature->InPartyByte())
        {
            if (!creature->IsInCombat())
            {
                creature->combatData->attackTargetId = -1;
            }
        }
    }
    return EndShared(command, object);
}

// FUNCTION: 0x00746D60
int CSCommandHandler::MoveToLocationEnd(Command *command, CCObject *object)
{
    CCCreature *creature = object->GetCreature();
    if (creature != 0 && endResult != 1)
    {
        creature->DropWalk();
    }
    unsigned char shared = object->deactivationPending;
    int result = EndShared(command, object);
    if (shared != 0)
    {
        object->SetActive(0);
    }
    return result;
}

// FUNCTION: 0x00746DC0
int CSCommandHandler::MoveToPointsEnd(Command *command, CCObject *object)
{
    return MoveToLocationEnd(command, object);
}

// FUNCTION: 0x00746DD0
int CSCommandHandler::MoveToObjectEnd(Command *command, CCObject *object)
{
    CCCreature *creature = object->GetCreature();
    if (creature != 0 && endResult != 1)
    {
        creature->DropWalk();
    }
    return EndShared(command, object);
}

// FUNCTION: 0x00746E10
int CSCommandHandler::TurnEnd(Command *command, CCObject *object)
{
    CCCreature *creature = object->GetCreature();
    if (creature != 0)
    {
        Math::Vector4f facing;
        facing.x = 0.0f;
        facing.y = 0.0f;
        facing.z = 0.0f;
        creature->movementController.SetDesiredFacing(&facing.x);
        creature->movementController.SetState(0);
    }
    return EndShared(command, object);
}

// FUNCTION: 0x00746E70
int CSCommandHandler::EquipItemEnd(Command *command, CCObject *object)
{
    return EndShared(command, object);
}

// FUNCTION: 0x00746E80
int CSCommandHandler::PlayAnimationEnd(Command *command, CCObject *object)
{
    if (object != 0)
    {
        CDataArrays *arr = command->data;
        if (arr != 0)
        {
            CCCreature *creature = object->GetCreature();
            if (creature != 0)
            {
                if (arr->GetFlag(5) == 1)
                {
                    creature->SetControllerInteractionCount(1);
                }
                creature->syncAlign.ReverseIfPositive();
            }
        }
    }
    unsigned char flag = object->deactivationPending;
    int result = EndShared(command, object);
    if (flag != 0)
    {
        object->SetActive(0);
    }
    return result;
}

// FUNCTION: 0x00746F00
int CSCommandHandler::MoveToObjectStart(Command *command, CCObject *object)
{
    CCCreature *self = object->GetCreature();
    if (self)
    {
        WideStringStream trace;
        {
            struct
            {
                Vector3 position;
                float padding;
            } tracePosition;
            tracePosition.position.x = self->position.x;
            tracePosition.position.y = self->position.y;
            tracePosition.position.z = self->position.z;
            trace << "Position before command: ";
            trace.stream.clear();
            trace << tracePosition.position;
        }
        {
            self->DebugTraceByTag(0x20, self->tagText, trace.str());
        }

        CDataArrays *actionData = new CDataArrays(*CommandData(command));
        actionData->SetInteger(2, GetMovementMode(self, command->type));

        unsigned int targetId = actionData->GetObject(0);
        CCObject *target = g_clientExoApp->GetObjectById(targetId);
        if (target)
        {
            if (target->AsPlaceable())
                self->AddSubAction(4, (int)actionData, 0, 0, 0);
            else
                self->AddSubAction(15, (int)actionData, 0, 0, 0);
        }
        else
        {
            return 0;
        }
    }
    return 1;
}

// FUNCTION: 0x00747250
int CSCommandHandler::ExecuteEffectEnd(Command *command, CCObject *object)
{
    if (object != 0)
    {
        if (command != 0 && command->data != 0)
        {
            CCCreature *c = object->GetCreature();
            if (c != 0)
            {
                c->SetControllerInteractionCount(1);
                c->EndManualPlacement();
                c->syncAlign.ReverseIfPositive();
                c->syncAlign.StopPartnerRate();
            }
        }
        if (object->effectList != 0)
        {
            int *p = (int *)(object->effectList->GetDword_0x0());
            if (p != 0 && p[9] == 8)
            {
                static_cast<SEffectsHolder *>(object)->SetAnimationPaused(0);
            }
        }
    }
    return EndShared(command, object);
}

// FUNCTION: 0x007472E0
int CSCommandHandler::InteractEnd(Command *command, CCObject *object)
{
    if (object != 0 && command != 0)
    {
        CCCreature *c = object->GetCreature();
        if (c != 0)
        {
            c->SetControllerInteractionCount(1);
            c->EndManualPlacement();
        }
    }
    return EndShared(command, object);
}

// FUNCTION: 0x00747330
int CSCommandHandler::FlyEnd(Command *command, CCObject *object)
{
    CCCreature *c = object->GetCreature();
    if (c != 0)
    {
        c->EnableControllerCollision();
    }
    return EndShared(command, object);
}

// FUNCTION: 0x00747360
int CSCommandHandler::DeathblowEnd(Command *command, CCObject *object)
{
    if (command != 0 && object != 0)
    {
        CDataArrays *arr = command->data;
        if (arr != 0)
        {
            CCCreature *c = object->GetCreature();
            if (c != 0)
            {
                if (arr->GetFlag(1))
                {
                    g_clientExoApp->gameModeController->cameraController->SetObjectFollowed(c->CGameObject_data.Get(),
                                                                                            false);
                }
                g_clientExoApp->ReleaseTimeScale(c->CGameObject_data.Get());
                c->SetControllerInteractionCount(1);
                c->EndManualPlacement();
                c->syncAlign.ReverseIfPositive();
                Math::Vector4f pos;
                pos.x = 0.0f;
                pos.y = 0.0f;
                pos.z = 0.0f;
                float minRadius = 0.0f;
                int ok = c->GetArea()->GetSafeLocation(&c->position, 5.0f, c->Movement(), 0, &pos, false, 0, minRadius);
                if (ok != 0)
                {
                    c->SetPosition(&pos, false);
                }
            }
        }
    }
    return EndShared(command, object);
}

// FUNCTION: 0x00747480
void CSCommandHandler::Initialize()
{
    startHandlers = (CSEndHandler *)::operator new(0xac);
    endHandlers = (CSEndHandler *)::operator new(0xac);
    int i = 0;
    do
    {
        startHandlers[i] = 0;
        endHandlers[i] = 0;
        i = i + 1;
    } while (i < 0x2b);
    startHandlers[1] = &CSCommandHandler::AttackStart;
    endHandlers[1] = &CSCommandHandler::AttackEnd;
    startHandlers[0x19] = &CSCommandHandler::UseAbilityStart;
    endHandlers[0x19] = &CSCommandHandler::UseAbilityEnd;
    startHandlers[0x1a] = &CSCommandHandler::FUN_007421D0;
    endHandlers[0x1a] = &CSCommandHandler::EndShared;
    startHandlers[0x12] = &CSCommandHandler::StartConversationStart;
    endHandlers[0x12] = &CSCommandHandler::EndShared;
    startHandlers[0x13] = &CSCommandHandler::ExamineStart;
    endHandlers[0x13] = &CSCommandHandler::EndShared;
    startHandlers[0x14] = &CSCommandHandler::MoveToLocationStart;
    endHandlers[0x14] = &CSCommandHandler::MoveToLocationEnd;
    startHandlers[0x16] = &CSCommandHandler::MoveToPointsStart;
    endHandlers[0x16] = &CSCommandHandler::MoveToPointsEnd;
    startHandlers[0x15] = &CSCommandHandler::MoveToObjectStart;
    endHandlers[0x15] = &CSCommandHandler::MoveToObjectEnd;
    startHandlers[0x21] = &CSCommandHandler::DriveStart;
    endHandlers[0x21] = &CSCommandHandler::DriveEnd;
    startHandlers[0x29] = &CSCommandHandler::TurnStart;
    endHandlers[0x29] = &CSCommandHandler::TurnEnd;
    startHandlers[0x1b] = &CSCommandHandler::DropItemStart;
    endHandlers[0x1b] = &CSCommandHandler::EndShared;
    startHandlers[0x1c] = &CSCommandHandler::PickupItemStart;
    endHandlers[0x1c] = &CSCommandHandler::EndShared;
    startHandlers[0x1d] = &CSCommandHandler::EquipItemStart;
    endHandlers[0x1d] = &CSCommandHandler::EquipItemEnd;
    startHandlers[0x1e] = &CSCommandHandler::UnequipItemStart;
    endHandlers[0x1e] = &CSCommandHandler::UnequipItemEnd;
    startHandlers[0x1f] = &CSCommandHandler::UseObjectStart;
    endHandlers[0x1f] = &CSCommandHandler::EndShared;
    startHandlers[0x17] = &CSCommandHandler::Command17Start;
    endHandlers[0x17] = &CSCommandHandler::EndShared;
    startHandlers[0x18] = &CSCommandHandler::Command18Start;
    endHandlers[0x18] = &CSCommandHandler::EndShared;
    startHandlers[0x20] = &CSCommandHandler::ExecuteEffectStart;
    endHandlers[0x20] = &CSCommandHandler::ExecuteEffectEnd;
    startHandlers[2] = &CSCommandHandler::AppearStart;
    endHandlers[2] = &CSCommandHandler::EndShared;
    startHandlers[3] = &CSCommandHandler::DisappearStart;
    endHandlers[3] = &CSCommandHandler::EndShared;
    startHandlers[4] = &CSCommandHandler::ForceFollowObjectStart;
    endHandlers[4] = &CSCommandHandler::EndShared;
    startHandlers[5] = &CSCommandHandler::Command05Start;
    endHandlers[5] = &CSCommandHandler::EndShared;
    startHandlers[6] = &CSCommandHandler::DoFunctionStart;
    endHandlers[6] = &CSCommandHandler::EndShared;
    startHandlers[7] = &CSCommandHandler::GiveItemStart;
    endHandlers[7] = &CSCommandHandler::EndShared;
    startHandlers[8] = &CSCommandHandler::TakeItemStart;
    endHandlers[8] = &CSCommandHandler::EndShared;
    startHandlers[9] = &CSCommandHandler::JumpToObjectStart;
    endHandlers[9] = &CSCommandHandler::EndShared;
    startHandlers[10] = &CSCommandHandler::JumpToLocationStart;
    endHandlers[10] = &CSCommandHandler::EndShared;
    startHandlers[0xb] = &CSCommandHandler::SpeakStringStart;
    endHandlers[0xb] = &CSCommandHandler::EndShared;
    startHandlers[0xc] = &CSCommandHandler::SpeakStrrefStart;
    endHandlers[0xc] = &CSCommandHandler::EndShared;
    startHandlers[0xd] = &CSCommandHandler::WaitStart;
    endHandlers[0xd] = &CSCommandHandler::EndShared;
    startHandlers[0xe] = &CSCommandHandler::PlayAnimationStart;
    endHandlers[0xe] = &CSCommandHandler::PlayAnimationEnd;
    startHandlers[0xf] = &CSCommandHandler::PlaySoundStart;
    endHandlers[0xf] = &CSCommandHandler::EndShared;
    startHandlers[0x10] =
        (CSEndHandler)(int (CSCommandHandler::*)(Command *, CCObject *))&CSCommandHandler::DefaultStart;
    endHandlers[0x10] = &CSCommandHandler::EndShared;
    startHandlers[0x11] =
        (CSEndHandler)(int (CSCommandHandler::*)(Command *, CCObject *))&CSCommandHandler::DefaultStart;
    endHandlers[0x11] = &CSCommandHandler::EndShared;
    startHandlers[0x24] = &CSCommandHandler::DoEventStart;
    endHandlers[0x24] = &CSCommandHandler::EndShared;
    startHandlers[0x26] = &CSCommandHandler::DeathblowStart;
    endHandlers[0x26] = &CSCommandHandler::DeathblowEnd;
    startHandlers[0x27] = &CSCommandHandler::SheathingStart;
    endHandlers[0x27] = &CSCommandHandler::EndShared;
    startHandlers[0x28] = &CSCommandHandler::SwitchWeaponSetsStart;
    endHandlers[0x28] = &CSCommandHandler::EndShared;
    startHandlers[0x25] = &CSCommandHandler::InteractStart;
    endHandlers[0x25] = &CSCommandHandler::InteractEnd;
    startHandlers[0x2a] = &CSCommandHandler::FlyStart;
    endHandlers[0x2a] = &CSCommandHandler::FlyEnd;

    unsigned int type;
    type = 0x12;
    if (movingCommandTypes.IndexOf(type) == -1)
        movingCommandTypes.push_back(type);
    type = 0x14;
    if (movingCommandTypes.IndexOf(type) == -1)
        movingCommandTypes.push_back(type);
    type = 0x16;
    if (movingCommandTypes.IndexOf(type) == -1)
        movingCommandTypes.push_back(type);
    type = 0x15;
    if (movingCommandTypes.IndexOf(type) == -1)
        movingCommandTypes.push_back(type);
    type = 0x1f;
    if (movingCommandTypes.IndexOf(type) == -1)
        movingCommandTypes.push_back(type);
    type = 0x21;
    if (movingCommandTypes.IndexOf(type) == -1)
        movingCommandTypes.push_back(type);

    C2DASource *table = reinterpret_cast<C2DASource *>(g_rules->gdaStore->FindTable(0x5e));
    int column = table->FindColumn(0x2e34881);
    unsigned char flag;
    for (int row = 0; row < 0x2b; ++row)
        table->GetBoolByIndices(row, column, &flag);
    ECBase::ECDynArray<int> third(0);
    ECBase::ECDynArray<int> first(0);
    ECBase::ECDynArray<int> second(0);
    type = 0x79d3e5b1;
    third.push_back(*(int *)&type);
    type = 0x0868dfa9;
    second.push_back(*(int *)&type);
    type = 0x052bea01;
    second.push_back(*(int *)&type);
    type = 0x1de44006;
    second.push_back(*(int *)&type);
    type = 0x97f088c1;
    first.push_back(*(int *)&type);
    combatAnimTable.Load(0x66, &first, &second, &third);
}

#include "CAppearance.h"

extern const float DAT_00B0F268;

static __forceinline float AppearanceRadius(const CCCreature *creature)
{
    return creature->appearance->radius;
}

static __forceinline void SetXYZ(Math::Vector4f &v, float x, float y, float z)
{
    v.x = x;
    v.y = y;
    v.z = z;
}

static __forceinline void InitXYZ(Math::Vector4f &v, const float &x, const float &y, const float &z)
{
    v.x = x;
    v.y = y;
    v.z = z;
}

static __forceinline Vector3 Scale3(const Math::Vector4f &v, const float &s)
{
    float dx = v.x;
    float dy = v.y;
    return Vector3(dx * s, dy * s, v.z * s);
}

static __forceinline float LengthSquared(const Math::Vector4f &v)
{
    return v.x * v.x + v.y * v.y + v.z * v.z;
}

// FUNCTION: 0x007452A0
int CSCommandHandler::StartConversationStart(Command *command, CCObject *object)
{
    CCCreature *creature = object->GetCreature();
    CDataArrays *data = command->data;
    int id = data->GetObject(0);
    CCObject *target = g_clientExoApp->GetObjectById(id);
    if (!creature)
        return 1;

    CDataArrays *action = new CDataArrays();
    action->SetObject(0, id);
    action->SetFlag(1, 1);
    float radius = target->GetInteractionRadius();
    if (radius == 0.0f)
    {
        float space = AppearanceRadius(creature);
        float distance =
            static_cast<float>(3.0 > space + DAT_00B0F268 ? 3.0 : AppearanceRadius(creature) + DAT_00B0F268);
        action->SetFloat(0, distance);
        int mode = GetMovementMode(creature, command->type);
        action->SetInteger(2, mode);
        object->AddSubAction(0xf, reinterpret_cast<int>(action), 0, 0, 0);
    }
    else
    {
        Math::Vector4f direction;
        InitXYZ(direction, target->orientation.x, target->orientation.y, target->orientation.z);
        Math::Vector4f normalized;
        direction.v = Vector3::Normalized(&normalized, &direction)->v;
        Math::Vector4f center;
        center.x = target->position.x;
        center.y = target->position.y;
        center.z = target->position.z;
        float distance = creature->PersonalSpace() + radius;
        __m128 targetPosition = target->position.v;
        Vector3 scaled = Scale3(direction, distance);
        SetXYZ(direction, scaled.x, scaled.y, scaled.z);
        Math::Vector4f approach;
        approach.v = _mm_add_ps(_mm_load_ps(&direction.x), targetPosition);
        Math::Vector4f offset;
        direction.v = _mm_sub_ps(creature->position.v, center.v);
        offset.v = _mm_sub_ps(approach.v, center.v);
        if (LengthSquared(direction) > LengthSquared(offset))
        {
            CAppearance *appearance = creature->appearance;
            float space = appearance->radius;
            action->SetFloat(0, space);
            action->SetVector(0, &approach);
            creature->AddSubAction(0xe, reinterpret_cast<int>(action), 0, 0, 0);
            action = new CDataArrays();
            action->SetVector(0, &center);
            creature->AddSubAction(0x28, reinterpret_cast<int>(action), 0, 0, 0);
        }
    }
    CDataArrays *conversation = new CDataArrays(*(data = command->data));
    conversation->SetFlag(0, 0);
    creature->AddSubAction(0xc, reinterpret_cast<int>(conversation), 0, 0, 0);
    return 1;
}

#include <CSCommandHandler.h>
#include <Command.h>
#include <CCCreature.h>
#include <CClientExoApp.h>
#include <CClientOptions.h>
#include <CGameEffect.h>
#include <DeathblowParams.h>
#include <Equipment.h>
#include <CCItem.h>
#include <CCCombatData.h>
#include <CAppearance.h>
#include <GdaTables.h>
#include <GameModeController.h>
#include <CameraControllerExplore.h>

extern CRules *g_rules;
extern CClientOptions *g_ClientOptions;

static __forceinline void ReadAppearanceString(unsigned short row, ECBase::ECString *out)
{
    g_rules->GetString(2, row, 0xdc9c928d, out);
}

static __forceinline void ReadAppearanceKind(unsigned short row, int *out)
{
    g_rules->GetInt(2, row, 0x8a442afe, out);
}

// FUNCTION: 0x00745E10
int CSCommandHandler::DeathblowStart(Command *command, CCObject *object)
{
    if (!object || !command || !command->data)
        return 0;
    CDataArrays *data = command->data;
    unsigned targetId = data->GetObject(0);
    unsigned row = data->GetInteger(0);
    CCCreature *creature = object->GetCreature();
    if (!creature || !creature->ForScript_IsHumanoid())
        return 0;
    MovementController *movement = &creature->movementController;
    movement->SetState(0);
    SyncAlign &alignment = creature->syncAlign;
    CCCreature *target = 0;
    SmartData::Attribute<unsigned int> *id = &creature->CGameObject_data;
    if (targetId != id->Get())
        target = g_clientExoApp->GetCreatureById(targetId);

    int placement = 0;
    creature->RemoveTemporaryAnimationTrees();
    if (!row)
    {
        bool piercing = true;
        Equipment *equipment = creature->equipment.Get();
        CCItem *item = equipment->slots.ItemIn(0);
        if (!item)
            return 0;
        int type = item->GetPiercingType();
        if (type == 2)
            piercing = false;
        else if (type != 1)
            return 0;

        bool special = false;
        int kind = 0;
        if (target)
        {
            Command *cmd = target->GetCurrentCommand();
            if (!cmd || !cmd->isStatic || cmd->type == 32)
            {
                if (!target->HasTopDeathEffect(false))
                {
                    if (GdaTables::GetAnimState(target->GetPlayingAnimation()) != 1)
                    {
                        CAppearance *appearance = target->appearance;
                        if (appearance && g_rules)
                        {
                            if (!g_ClientOptions->attr88.Get())
                                special = false;
                            else
                            {
                                ECBase::ECString name;
                                ReadAppearanceString(appearance->appearanceType, &name);
                                if (name.size() > 0u)
                                    special = true;
                            }
                            if (!target->ForScript_IsHumanoid())
                            {
                                ReadAppearanceKind(appearance->appearanceType, &kind);
                                if (kind == 2)
                                {
                                    kind = 1;
                                    placement = creature->FindDeathblowSyncPlacement(target);
                                    if (placement <= 1)
                                        placement = 1;
                                }
                                else if (kind >= 0)
                                    goto chooseAnimation;
                                else
                                    goto applyDeathblow;
                            }
                        }
                        goto chooseAnimation;
                    }
                    goto applyDeathblow;
                }
                else
                    target = 0;
            }
            goto applyDeathblow;
        }
    chooseAnimation:
        int style = 0;
        if (creature->combatData && !placement)
            style = creature->combatData->weaponStyle;
        int specialValue = special, piercingValue = piercing;
        {
            ECBase::ECDynArray<int> specialValues(0), weaponValues(0), targetValues(0);
            specialValues.push_back(specialValue);
            targetValues.push_back(placement);
            targetValues.push_back(kind);
            targetValues.push_back(style);
            weaponValues.push_back(piercingValue);
            row = combatAnimTable.PickRandomAnimation(&weaponValues, &targetValues, &specialValues);
        }
    }
    else if (row - 0x13 <= 4)
        placement = row - 0x12;
applyDeathblow:
    if (alignment.record)
        alignment.record->dwarfOffset = 1.0f;
    CCCreature *paramsTarget = target;
    if (target)
    {
        CGameEffect *effect = new CGameEffect(7);
        effect->durationType = 6;
        CGameEffect::SetCreatorFromObjectId(effect, id->Get());
        if (row)
        {
            effect->SetInteger(0, row);
            effect->SetInteger(1, 1);
        }
        else
        {
            effect->SetInteger(0, 1);
            effect->SetInteger(1, 0);
        }
        if (placement)
            effect->engineParams.SetInteger(3, 1);
        target->AddEffect(effect);
        ECBase::ECString name;
        if (paramsTarget->GetSyncTreeName(&name))
        {
            CDataArrays *sub = new CDataArrays;
            sub->SetString(0, &name);
            sub->SetInteger(1, 1);
            sub->SetFlag(1, 1);
            object->AddSubAction(5, reinterpret_cast<int>(sub), 1, 0, 0);
            data->SetString(0, &name);
        }
    }

    int anim = 0x6b;
    if (row)
        anim = GdaTables::GetDeathAnimation(row, 0, 1);
    DeathblowParams *params = 0;
    if (paramsTarget)
    {
        DeathblowParams *newParams = new DeathblowParams;
        params = newParams;
        newParams->isInitiator = 1;
        SmartData::Attribute<unsigned int> *other = &paramsTarget->CGameObject_data;
        newParams->partnerId = other->Get();
        unsigned partner = other->Get();
        int syncPlacement = placement;
        creature->syncAlign.partnerId = partner;
        if (syncPlacement > 0)
        {
            CAppearance *targetAppearance = target->appearance;
            if (targetAppearance)
            {
                newParams->tableId = syncPlacement + 0x75;
                newParams->rowId = targetAppearance->appearanceType;
            }
        }
        else
        {
            newParams->distanceOffset =
                -(CCObject::PersonalSpaces(reinterpret_cast<int *>(creature), reinterpret_cast<int *>(target)) + 1.2f);
            newParams->blendTime = 0.15f;
        }
        unsigned tableId = 0x76;
        if (newParams->tableId != 0)
            tableId = newParams->tableId;
        alignment.SetDwarfOffsetFromTable(tableId, target->appearance->appearanceType, id->Get());
        creature->manualPlacement = 1;
    }

    int result = CCObject::AddPlayAnimationSubAction(creature, anim, 0, 0, 1, -1, reinterpret_cast<int *>(params));
    if (params)
        delete params;
    if (result)
    {
        g_clientExoApp->AcquireTimeScale(id->Get());
        if (placement)
        {
            g_clientExoApp->gameModeController->cameraController->SetObjectFollowed(id->Get(), true);
            data->SetFlag(1, 1);
        }
    }
    return result;
}

// FUNCTION: 0x007421D0
int CSCommandHandler::EquipItemStart(Command *, CCObject *)
{
    return 1;
}

int CSCommandHandler::UnequipItemStart(Command *, CCObject *)
{
    return 1;
}

// FUNCTION: 0x00A21F90
int CSCommandHandler::AppearStart(Command *, CCObject *)
{
    return 0;
}

int CSCommandHandler::DisappearStart(Command *, CCObject *)
{
    return 0;
}

// the exe folds this trivial body with Stub::ReturnTrue_8 (0x007421D0)
int CSCommandHandler::FUN_007421D0(Command *, CCObject *)
{
    return 1;
}

// ICF-folded into DefaultStart (0x007425A0)
int CSCommandHandler::Command17Start(Command *, CCObject *object)
{
    return object != 0;
}

int CSCommandHandler::Command18Start(Command *, CCObject *object)
{
    return object != 0;
}

int CSCommandHandler::Command05Start(Command *, CCObject *object)
{
    return object != 0;
}

// ICF-folded into MoveToObjectEnd (0x00746DD0)
int CSCommandHandler::DriveEnd(Command *command, CCObject *object)
{
    CCCreature *creature = object->GetCreature();
    if (creature != 0 && endResult != 1)
    {
        creature->DropWalk();
    }
    return EndShared(command, object);
}

// ICF-folded into EquipItemEnd (0x00746E70)
int CSCommandHandler::UnequipItemEnd(Command *command, CCObject *object)
{
    return EndShared(command, object);
}
