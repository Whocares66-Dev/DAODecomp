#include "CSSubActionHandler.h"
#include "SubAction.h"
#include "SubActions.h"
#include "CDataArrays.h"
#include "CCObject.h"
#include "CCCreature.h"
#include "CScriptEvent.h"
#include "MovementController.h"
#include "MovementPath.h"
#include "Math/Vector4f.h"

static __forceinline void ClearAlternate(MovementController& mc)
{
    MovementPath* path = mc.alternatePath;
    mc.alternateInUse = false;
    if (path) {
        path->Free();
        delete path;
        mc.alternatePath = 0;
    }
    mc.alternatePath = 0;
}

bool CSSubActionHandler::HasCreatureAndSubAction(CCCreature* creature, SubAction* subAction)
{
    if (creature == 0)
        return false;
    return subAction != 0 ? true : false;
}

bool CSSubActionHandler::HasData(CDataArrays* data, CCCreature* creature)
{
    return data ? true : false;
}

extern const float DAT_00AE7538;
extern const double DAT_00B03BE8;

// FUNCTION: 0x007A9BD0
int CSSubActionHandler::MoveToMultiLocations(SubAction* subAction, CCObject* owner)
{
    struct { Math::Vector4f pos, point, goal; } vectors;
    CCCreature* creature = owner->GetCreature();
    if (!HasCreatureAndSubAction(creature, subAction))
        return -3;
    CDataArrays* data = subAction->data;
    if (!HasData(data, creature))
        return -3;
    CCArea* area = creature->Area();
    if (!area)
        return -3;

    int count = data->GetInteger(4);
    if (!data->GetFlag(0)) {
        vectors.pos.x = creature->position.x;
        vectors.pos.y = creature->position.y;
        vectors.pos.z = creature->position.z;
        data->SetVector(2, &vectors.pos);
        data->SetFlag(3, 1);
        data->SetFlag(4, 1);
        data->SetFlag(14, 1);
        float maximum = data->GetFloat(0);
        float minimum = data->GetFloat(1);
        if (count > 0) {
            int i = 5;
            int remaining = count;
            do {
                Math::Vector4f* v = data->GetVector(i);
                vectors.point.x = v->x;
                vectors.point.y = v->y;
                vectors.point.z = v->z;
                PlainApproachGoal((Vector3*)&vectors.goal, area, creature, (const Vector3*)&vectors.point, minimum, maximum);
                data->SetVector(i, &vectors.goal);
                ++i;
            } while (--remaining);
        }
        ClampRangeFloats(data);
        double d0 = data->GetFloat(0);
        double diff = d0 - data->GetFloat(1);
        data->SetFloat(2, (float)(0.0 > diff ? 0.0 : ((double)data->GetFloat(0) - data->GetFloat(1))));
        ClearAlternate(creature->movementController);
    }

    int current = data->GetInteger(5);
    bool loop = data->GetFlag(15) != 0;
    bool last = !loop && current == count - 1;
    int index = current + 5;
    data->SetVector(1, data->GetVector(index));
    int result = MoveUpdate(creature, data, 0.05f, 7);
    bool flag = data->GetFlag(4) != 0;

    if (last || flag) goto done;
    {
        Math::Vector4f* v = data->GetVector(index);
        vectors.point.x = v->x;
        vectors.point.y = v->y;
        vectors.point.z = v->z;
        float distance = data->GetFloat(2);
        if ((loop || current < count - 1) && distance < DAT_00B03BE8)
            distance = DAT_00AE7538;
        bool reached = result != 0;
        if (reached || SubActions::WithinBand(&creature->position, &vectors.point, distance, 0.0f)) {
            CScriptEvent* event = new CScriptEvent();
            event->type = 0x4f;
            event->creator = creature->CGameObject_data.Get();
            event->SetInteger(0, current);
            event->SetInteger(1, count);
            creature->RunEventScript(event);
            ++current;
            if (loop && current == count)
                current = 0;
            if (current < count) {
                data->SetInteger(5, current);
                if (!reached && (unsigned char)creature->movementController.HasAlternatePath()) {
                    creature->movementController.AdoptAlternatePath();
                    creature->movementController.SelectPrimaryPath();
                    data->SetFlag(4, data->GetFlag(14));
                    return 0;
                }
                data->SetFlag(3, 1);
                data->SetFlag(4, 1);
                data->SetInteger(6, current);
                return 0;
            }
            return 1;
        }

        int next = data->GetInteger(6);
        bool flag14 = data->GetFlag(14) != 0;
        int prev = next - 1;
        bool advanced = false;
        if (prev < 0)
            prev += count;
        if (current != next) {
            if (current != prev || !flag14) {
            done:
                if (result)
                    ClearAlternate(creature->movementController);
                return result;
            }
        } else {
            advanced = true;
            ++next;
            if (loop && next == count)
                next = 0;
            flag14 = true;
            data->SetFlag(14, 1);
        }
        if (next >= count) goto done;
        data->SetInteger(6, next);
        if (advanced) data->SetFlag(3, 1);
        else data->SetFlag(3, 0);
        data->SetFlag(4, flag14);
        MovementController* movement = &creature->movementController;
        movement->CreateAlternatePath();
        data->SetVector(4, data->GetVector(index));
        data->SetVector(1, data->GetVector(next + 5));
        if (MoveUpdate(creature, data, 0.05f, 9))
            return result;
        {
            bool moved = data->GetFlag(4) != 0;
            data->SetFlag(14, moved);
        }
        data->SetFlag(4, 0);
        movement->SelectPrimaryPath();
        return 0;
    }
}
