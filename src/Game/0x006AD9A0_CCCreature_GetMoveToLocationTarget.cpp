#include "ECStack.h"
#include "CCObject.h"
#include "CCCreature.h"
#include "Command.h"
#include "CDataArrays.h"
#include <xmmintrin.h>

// The cursor's constructor is a function of its own in the exe (0x005389F0), called out of line.
template<> std::pair<std::list<Command*>::iterator, bool>::pair();

// FUNCTION: 0x006AD9A0
bool CCCreature::GetMoveToLocationTarget(Math::Vector4f* targetOut)
{
    ECStack<Command*>* st = reinterpret_cast<ECStack<Command*>*>(&commandQueue);
    Command* cmd;
    if (!commandQueue.empty())
    {
        ECStack<Command*>::Cursor pr;
        Command* v = *st->Top(&pr);
        if (pr.second)
        {
            do
            {
                if (v != 0 && v->type == 0x14)
                {
                    cmd = v;
                    goto found;
                }
                v = *st->GetPrev(&pr);
            } while (pr.second);
        }
    }
    {
        Command* cur = reinterpret_cast<Command*>(GetCurrentCommand());
        if (cur == 0 || cur->type != 0x14)
        {
            return false;
        }
        cmd = cur;
    }
found:
    targetOut->v = cmd->data->GetVector(0)->v;
    if (cmd->data->GetFlag(6) == 1)
    {
        return true;
    }
    return false;
}
