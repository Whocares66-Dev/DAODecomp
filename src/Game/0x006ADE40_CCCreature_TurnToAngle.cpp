// Candidate for 0x006ADE40 CCCreature::TurnToAngle.
#include <utility>
#include "CCCreature.h"
#include "CurrentActionQueue.h"
#include "Command.h"
#include "SubAction.h"
#include "Math/Vector4f.h"
#include <dao_x87.h>
#include "CDataArrays.h"

// The cursor's constructor is a function of its own in the exe (0x005389F0), called out of line.
template<> std::pair<std::list<SubAction*>::iterator, bool>::pair();
template<> std::pair<std::list<Command*>::iterator, bool>::pair();

// FUNCTION: 0x006ADE40
void CCCreature::TurnToAngle(float angle)
{
    float rad = (float)(-angle * 0.017453279346227646);
    float s, c;
    DAO_SinCos(rad, &s, &c);
    Math::Vector4f v(s, c, 0.0f);

    Command* node = currentActionQueue->command;
    if (node != 0 && node->type == 0x29)
    {
        ECBase::ECList<SubAction*>* list = &currentActionQueue->subActions;
        ECBase::ECList<SubAction*>::Cursor pr;
        SubAction** it = list->GetFirst(&pr);
        SubAction* sub = *it;
        while (pr.second == 1)
        {
            if (sub != 0 && sub->type == 0x28)
            {
                CDataArrays* d = sub->data;
                if (d != 0)
                {
                    d->SetVector(0, &v);
                    return;
                }
            }
            it = list->GetNext_0xC(&pr);
            sub = *it;
        }
    }
    else
    {
        ECBase::ECList<Command*>::Cursor pr;
        Command** it = commandQueue.GetFirst(&pr);
        node = *it;
        while (pr.second)
        {
            if (node != 0 && node->type == 0x29)
            {
                CDataArrays* d = node->data;
                if (d != 0)
                {
                    d->SetVector(0, &v);
                    return;
                }
            }
            it = commandQueue.GetNext_0xC(&pr);
            node = *it;
        }
    }
    QueueTurnCommand(angle);
}
