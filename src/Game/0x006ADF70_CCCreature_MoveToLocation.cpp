// Candidate for 0x006ADF70 CCCreature::MoveToLocation.

#include <utility>
#include "CCCreature.h"
#include "CurrentActionQueue.h"
#include "Command.h"
#include "SubAction.h"
#include "Math/Vector4f.h"
#include "CDataArrays.h"

// The cursor's constructor is a function of its own in the exe (0x005389F0), called out of line.
template<> std::pair<std::list<SubAction*>::iterator, bool>::pair();

// FUNCTION: 0x006ADF70
void CCCreature::MoveToLocation(Math::Vector4f* point, int run, float distance, int playerIssued, int delay)
{
    Command* obj = currentActionQueue->command;
    if (obj == 0 || obj->type != 0x14)
    {
        QueueMoveToLocation(point, run, distance, playerIssued, delay, 0, 0, 1, -1, 0, 0);
        return;
    }
    obj->playerIssued = 1;
    ECBase::ECList<SubAction*>* list = &currentActionQueue->subActions;
    ECBase::ECList<SubAction*>::Cursor pr;
    SubAction** slot = list->GetFirst(&pr);
    SubAction* node = *slot;
    while (pr.second == 1)
    {
        if (node != 0 && node->type == 0xe)
        {
            CDataArrays* d = node->data;
            if (d != 0)
            {
                d->SetFlag(1, run);
                d->SetFloat(0, distance);
                d->SetVector(1, point);
                d->SetFlag(3, 1);
                d->SetFlag(6, playerIssued);
                d->SetInteger(0, delay);
                break;
            }
        }
        slot = list->GetNext_0xC(&pr);
        node = *slot;
    }
    if (obj->data != 0)
    {
        obj->data->SetVector(0, point);
        obj->data->SetFlag(6, playerIssued);
    }
}
