// CCObject command queue methods (0x0073C5E0..0x0073D4D0) plus CCCreature::ForScript_IsConjuring (0x0073C7B0).
#include <windows.h>
#include "CCObject.h"
#include "CCCreature.h"
#include "CClientExoApp.h"
#include "AIMaster.h"
#include "CSCommandHandler.h"
#include "CSSubActionHandler.h"
#include "CurrentActionQueue.h"
#include "Command.h"
#include "SubAction.h"
#include "SubActionPool.h"
#include "CDataArrays.h"
#include "CRules.h"
#include "GdaStore.h"
#include "C2DASource.h"
#include "WideStringStream.h"
#include "CommandParameterBlock.h"
#include "Game/ScriptConstants.h"
#include "Math/Vector4f.h"
#include "ObjectTimer.h"

static __forceinline int MaxInt(int a, int b)
{
    return a < b ? b : a;
}

class Commands
{
  public:
    int Start(void *a, void *b); // 0x0064A500
    void End(int a);             // 0x0064A510
};

extern CClientExoApp *g_clientExoApp;
extern CRules *g_rules;

typedef ECBase::ECList<Command *>::Cursor CommandCursor;

template __declspec(noinline) __declspec(noalias) std::pair<std::list<Command *>::iterator, bool>::pair();
template __declspec(noinline) std::list<Command *>::size_type std::list<Command *>::size() const;
template __declspec(noinline) std::pair<std::list<SubAction *>::iterator, bool>::pair();

namespace std
{
template __declspec(noinline) void list<SubAction *>::push_front(SubAction *const &);
template __declspec(noinline) void list<SubAction *>::push_back(SubAction *const &);
} // namespace std

template __declspec(noinline) WideStringStream &WideStringStream::operator<< <unsigned long>(unsigned long);

// From src/Game/0x0073C5E0_CCObject_GetPreviousCommand.cpp
// FUNCTION: 0x0073C5E0
Command *CCObject::GetPreviousCommand()
{
    return previousCommand;
}

// From src/Game/0x0073C5F0_CCObject_GetCurrentCommand.cpp
// FUNCTION: 0x0073C5F0
Command *CCObject::GetCurrentCommand()
{
    return this->currentActionQueue->command;
}

// From src/Game/0x0073C600_CCObject_GetCurrentCommandType.cpp
// FUNCTION: 0x0073C600
int CCObject::GetCurrentCommandType()
{
    Command *cur = currentActionQueue->command;
    if (cur != 0)
    {
        return cur->type;
    }
    return ScriptConst::COMMAND_TYPE_INVALID;
}

// From src/Game/0x0073C650_CCObject_HasCommandOfType.cpp
// FUNCTION: 0x0073C650
unsigned char CCObject::HasCommandOfType(int type)
{
    bool found = true;
    if (GetCurrentCommandType() != type)
    {
        found = false;
        CommandCursor it;
        Command *node = *commandQueue.GetFirst(&it);
        while (node)
        {
            if (node->type == type)
            {
                found = true;
                break;
            }
            node = *commandQueue.GetNext_0xC(&it);
        }
    }
    return found;
}

// From src/Game/0x0073C6D0_CCObject_GetCommandByIndex.cpp
// FUNCTION: 0x0073C6D0
int CCObject::GetCommandByIndex(unsigned short param_1)
{
    CommandCursor it;
    Command *cmd = *commandQueue.GetFirst(&it);
    unsigned int idx = 0;
    if (cmd != 0)
    {
        do
        {
            if (idx == param_1)
            {
                return (int)cmd;
            }
            cmd = *commandQueue.GetNext_0xC(&it);
            ++idx;
        } while (cmd != 0);
    }
    return 0;
}

// From src/Game/0x0073C730_CCObject_ClearCurrentCommand.cpp
// FUNCTION: 0x0073C730
void CCObject::ClearCurrentCommand(int p1, int p2, unsigned char p3, unsigned char p4)
{
    Command *cmd = GetCurrentCommand();
    if (cmd != 0 && (cmd->isStatic == 0 || (cmd->isStatic == 1 && (p2 == 1 || p4 != 0))))
    {
        CurrentActionQueue *q = currentActionQueue;
        SubAction *head = q->subActions.front();
        if (head == 0 || p3 == 1 || (p3 == 0 && head->uninterruptible == 0))
        {
            currentActionQueue->ReleaseSubActions();
            typedef void (Commands::*CommandsEnd4Fn)(CCObject *, Command *, int, int);
            (((Commands *)g_clientExoApp->aiMaster)->*reinterpret_cast<CommandsEnd4Fn>(&Commands::End))(this, cmd, p1,
                                                                                                        p2);
        }
    }
}

// FUNCTION: 0x0073C7B0
unsigned int CCCreature::ForScript_IsConjuring()
{
    SubAction *const &action = currentActionQueue->subActions.front();
    if (action)
        return action->type;
    return 0;
}

// From src/Game/0x0073C7D0_CCObject_StartNextCommand.cpp
// FUNCTION: 0x0073C7D0
void CCObject::StartNextCommand()
{
    if (!commandQueue.empty())
    {
        Command *cmd = commandQueue.PopFront();
        if (cmd != 0)
        {
            Commands *m = (Commands *)g_clientExoApp->aiMaster;
            if (m != 0)
            {
                m->Start(this, cmd);
            }
        }
    }
}

// From src/Game/0x0073C930_CCObject_ForScript_ClearAllCommands.cpp
// FUNCTION: 0x0073C930
void CCObject::ForScript_ClearAllCommands(bool a, bool b)
{
    CSCommandHandler *h = g_clientExoApp->aiMaster->commandHandler;
    CommandCursor it;
    Command *item = *commandQueue.GetFirst(&it);
    while (it.second == 1)
    {
        Command *cur = item;
        Command *next = *commandQueue.GetNext_0xC(&it);
        if (cur != 0 && cur->isStatic == 0)
        {
            commandQueue.ListRemoveValue(&item);
            h->pool.Release(&item);
        }
        item = next;
    }
    ClearCurrentCommand(ScriptConst::COMMAND_FAILED_COMMAND_CLEARED, 0, a, b);
}

// From src/Game/0x0073C9E0_CCObject_ForScript_RemoveCommand.cpp
// FUNCTION: 0x0073C9E0
void CCObject::ForScript_RemoveCommand(short commandId)
{
    CommandCursor it;
    Command *cur = GetCurrentCommand();
    if (cur != 0 && cur->sequence == (unsigned short)commandId)
    {
        ClearCurrentCommand(ScriptConst::COMMAND_FAILED_COMMAND_CLEARED, 0, 1, 0);
        return;
    }
    for (Command *cmd = *commandQueue.GetFirst(&it); cmd != 0; cmd = *commandQueue.GetNext_0xC(&it))
    {
        if (cmd->sequence == (unsigned short)commandId)
        {
            int outIt[3];
            commandQueue.erase(outIt, &it);
            g_clientExoApp->aiMaster->commandHandler->pool.Release(&cmd);
            return;
        }
    }
}

// From src/Game/0x0073CA90_CCObject_ForScript_RemoveCommandByIndex.cpp
// FUNCTION: 0x0073CA90
void CCObject::ForScript_RemoveCommandByIndex(unsigned short param_1)
{
    CommandCursor it;
    Command *item = *commandQueue.GetFirst(&it);
    unsigned int idx = 0;
    if (item != 0)
    {
        do
        {
            if (idx == param_1)
            {
                int outIt[3];
                commandQueue.erase(outIt, &it);
                g_clientExoApp->aiMaster->commandHandler->pool.Release(&item);
                return;
            }
            item = *commandQueue.GetNext_0xC(&it);
            ++idx;
        } while (item != 0);
    }
}

// From src/Game/0x0073CB20_CCObject_SetPreviousCommand.cpp
// FUNCTION: 0x0073CB20
void CCObject::SetPreviousCommand(void *command)
{
    if (previousCommand != 0)
    {
        g_clientExoApp->aiMaster->commandHandler->pool.Release(&previousCommand);
        previousCommand = (Command *)command;
        return;
    }
    previousCommand = (Command *)command;
}

// From src/Game/0x0073CB60_CCObject_RunCurrentCommand.cpp
// FUNCTION: 0x0073CB60
int CCObject::RunCurrentCommand(int a, int b, unsigned int dt)
{
    AIMaster *ai = g_clientExoApp->aiMaster;
    CSSubActionHandler *handler = ai->subActionHandler;
    int ret = 1;
    unsigned int elapsed = 0;
    ECBase::ECList<SubAction *>::Cursor pr;
    ECBase::ECList<SubAction *> *list = &currentActionQueue->subActions;
    SubAction **p = list->GetFirst(&pr);
    SubAction *sa = *p;
    if (pr.second != (unsigned char)ret)
        return ret;
    do
    {
        if (sa)
        {
            unsigned int delay = sa->startDelayMs;
            if ((int)delay > 0 && sa->durationMs > 0)
            {
                unsigned int t = delay;
                if ((int)delay <= (int)elapsed)
                    t = elapsed;
                elapsed = t;
                int d = delay - dt;
                sa->SetStartDelayMs(MaxInt(d, 0));
            }
            if (elapsed < dt && sa->startDelayMs == 0)
            {
                int dur = sa->durationMs;
                if (dur > 0 && sa->elapsedMs < dur)
                {
                    unsigned int el = sa->elapsedMs;
                    unsigned int end = dur - el + elapsed;
                    if (end >= dt)
                        end = dt;
                    sa->elapsedMs -= elapsed;
                    sa->elapsedMs += end;
                    elapsed = end;
                }
                currentActionQueue->running = sa;
                ret = ai->subActionHandler->Execute(this, sa);
                currentActionQueue->running = 0;
                if (currentActionQueue->clearedWhileRunning)
                {
                    ret = ScriptConst::COMMAND_FAILED_COMMAND_CLEARED;
                    currentActionQueue->clearedWhileRunning = 0;
                }
                else if (ret == 0)
                {
                    elapsed = dt;
                    goto next;
                }
                currentActionQueue->RemoveSubAction(sa);
                SubAction *tmp = sa;
                handler->pool.Release(&tmp);
                if (ret != 1)
                    return ret;
                list = &currentActionQueue->subActions;
                p = list->GetFirst(&pr);
                sa = *p;
                continue;
            }
        }
    next:
        p = currentActionQueue->subActions.GetNext_0xC(&pr);
        sa = *p;
    } while (pr.second == 1);
    return ret;
}

// From src/Game/0x0073CF20_CCObject_LinkSubAction.cpp
// FUNCTION: 0x0073CF20
void CCObject::LinkSubAction(SubAction *subAction, int front)
{
    if (front != 0)
    {
        currentActionQueue->subActions.push_front(subAction);
        return;
    }
    currentActionQueue->subActions.push_back(subAction);
}

// From src/Game/0x0073D000_CCObject_QueueNewCommand.cpp
// FUNCTION: 0x0073D000
int CCObject::QueueNewCommand(int type, int a2, int a3, int a4, int a5, int a6, unsigned char a7)
{
    Command *cmd = g_clientExoApp->aiMaster->commandHandler->NewCommand();
    cmd->SetType(type);
    cmd->data = reinterpret_cast<CDataArrays *>(a2);
    cmd->isStatic = a4;
    cmd->signalComplete = a7;
    cmd->playerIssued = a5;
    AddCommand(cmd, a3, a6);
    return 1;
}

// From src/Game/0x0073D060_CCObject_QueuePlayerCommand.cpp
// FUNCTION: 0x0073D060
void CCObject::QueuePlayerCommand(int a, int b, int c)
{
    QueueNewCommand(a, b, c, 0, 1, -1, 1);
}

// From src/Game/0x0073D080_CCObject_QueueJumpToLocation.cpp
// FUNCTION: 0x0073D080
int CCObject::QueueJumpToLocation(void *position, int area, int flag, int a4, int a5)
{
    CDataArrays *p = new CDataArrays();
    p->SetVector(0, (Math::Vector4f *)position);
    p->SetVector(1, &orientation);
    p->SetFlag(0, flag);
    p->SetObject(0, area);
    QueueNewCommand(ScriptConst::COMMAND_TYPE_JUMP_TO_LOCATION, (int)p, a4, a5, 0, -1, 1);
    return 1;
}

// From src/Game/0x0073D150_CCObject_QueuePlayAnimation.cpp
// FUNCTION: 0x0073D150
int CCObject::QueuePlayAnimation(void *block, int a2, int a3, int a4)
{
    CDataArrays *p = new CDataArrays();
    CommandParameterBlock *params = (CommandParameterBlock *)block;
    p->SetInteger(0, params->animationId);
    p->SetInteger(7, params->playFlag);
    p->SetInteger(1, params->animationType);
    p->SetFloat(3, params->speed);
    p->SetString(0, &params->name);
    QueueNewCommand(ScriptConst::COMMAND_TYPE_PLAY_ANIMATION, (int)p, a2, a3, 0, a4, 1);
    return 1;
}

// From src/Game/0x0073D320_CCObject_StepCommands.cpp
// FUNCTION: 0x0073D320
void CCObject::StepCommands(int p1, int p2)
{
    if (!active)
        return;
    if (currentActionQueue->subActions.empty())
    {
        if (GetCurrentCommandType() != ScriptConst::COMMAND_TYPE_INVALID)
            ClearCurrentCommand(ScriptConst::COMMAND_SUCCESSFUL, 1, 1, 0);
        if (commandQueue.empty())
            return;
        StartNextCommand();
    }
    int dt = objectTimer->deltaMilliseconds;
    int r = RunCurrentCommand(p1, p2, dt);
    if (r != 1 && r != 0)
    {
        WideStringStream ss;
        int t = GetCurrentCommandType();
        ss << "Action Failed, Clearing Current Command: " << (unsigned long)t;
        DebugTraceByTag(0x20, tagText, ss.str());
        ClearCurrentCommand(r, 1, 1, 0);
    }
}

// From src/Game/0x0073D4D0_CCObject_AddSubAction.cpp
// FUNCTION: 0x0073D4D0
void CCObject::AddSubAction(int a, CDataArrays *b, int front, unsigned char c, int d)
{
    CSSubActionHandler *h = g_clientExoApp->aiMaster->subActionHandler;
    SubAction *subAction = static_cast<SubActionPool *>(&h->pool)->New();
    subAction->type = a;
    subAction->data = b;
    subAction->uninterruptible = c;
    subAction->durationMs = d;
    LinkSubAction(subAction, front);
}
