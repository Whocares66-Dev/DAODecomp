// The original translation unit of the object 0x0073C5E0..0x0073D4E0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

// CCObject command queue methods (0x0073C5E0..0x0073D4D0) plus CCCreature::ForScript_IsConjuring (0x0073C7B0).
#include "PCH/GamePCH.h"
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

extern CClientExoApp *g_clientExoApp;

extern CRules *g_rules;

typedef ECBase::ECList<Command *>::Cursor CommandCursor;

template <> std::pair<std::list<Command *>::iterator, bool>::pair();

template __declspec(noinline) std::pair<std::list<SubAction *>::iterator, bool>::pair();

namespace std
{
template __declspec(noinline) void list<SubAction *>::push_front(SubAction *const &);

template __declspec(noinline) void list<SubAction *>::push_back(SubAction *const &);

} // namespace std

template <> WideStringStream &WideStringStream::operator<< <const char *>(const char *);
template <> WideStringStream &WideStringStream::operator<< <unsigned long>(unsigned long);
template <> int ECBase::ECDynArray<SubAction *>::IndexOf(SubAction *const &);
template <> void std::vector<void *>::push_back(void *const &);
template <> void Core::ListQueue<Command *>::ListRemoveValue(Command *const *);

template __declspec(noinline) void std::vector<SubAction *>::resize(size_type n);

#include "Multithreading/ScopedLock.h"
#include "ECBase/ECDynArrayOps.h"
#include "CCCombatData.h"
#include "CCCreatureStats.h"
#include "CScriptEvent.h"

// The command queue's push_front (0x0073CCD0) and push_back (0x00698C30) are
// out of line in the exe.
template __declspec(noinline) void std::list<Command *>::push_front(Command *const &);

template __declspec(noinline) void std::list<Command *>::push_back(Command *const &);

// FUNCTION: 0x0071C190 ECBase::ECList<Command *>::GetNext_0xC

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

// FUNCTION: 0x0073C620 ECBase::ECDynArray<SubAction *>::GetAt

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
int CCObject::GetCommandByIndex(unsigned short index)
{
    CommandCursor it;
    Command *cmd = *commandQueue.GetFirst(&it);
    unsigned int idx = 0;
    if (cmd != 0)
    {
        do
        {
            if (idx == index)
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
void CCObject::ClearCurrentCommand(int result, int immediateEvent, unsigned char hard, unsigned char andStatic)
{
    Command *cmd = GetCurrentCommand();
    if (cmd != 0 && (cmd->isStatic == 0 || (cmd->isStatic == 1 && (immediateEvent == 1 || andStatic != 0))))
    {
        CurrentActionQueue *q = currentActionQueue;
        SubAction *head = q->subActions.front();
        if (head == 0 || hard == 1 || (hard == 0 && head->uninterruptible == 0))
        {
            currentActionQueue->ReleaseSubActions();
            g_clientExoApp->aiMaster->EndCommand(this, cmd, result, immediateEvent);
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
            AIMaster *m = g_clientExoApp->aiMaster;
            if (m != 0)
            {
                m->StartCommand(this, cmd);
            }
        }
    }
}

// From src/Game/0x0073C810_SubActionPool_Release.cpp
// FUNCTION: 0x0073C810
template <> void ChunkPool<SubAction>::Release(SubAction **record)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    unsigned int idx = (unsigned int)records.IndexOf(*record);
    if (idx == 0xffffffff)
    {
        return;
    }
    if (idx >= usedCount)
    {
        return;
    }
    (*record)->FreeData();
    usedCount = usedCount - 1;
    *records.GetOrDefault(idx) = *records.GetOrDefault(usedCount);
    *records.GetOrDefault(usedCount) = *record;
    *record = 0;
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
            commandQueue.erase(&it);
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
                commandQueue.erase(&it);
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

// FUNCTION: 0x0073CD10
int CCObject::AddCommand(Command *command, int where, int mode)
{
    if (command == 0)
    {
        return 0;
    }
    Command *cmd = command;
    int playerIssued = cmd->playerIssued;
    if (playerIssued != 0)
    {
        CScriptEvent *ev = new CScriptEvent();
        ev->type = 0x5e;
        ev->creator = CGameObject_data.Get();
        ev->SetObject(0, CGameObject_data.Get());
        ev->SetInteger(0, cmd->type);
        RunEventScript(ev);
    }
    unsigned int columnHash = 0xed36668a;
    unsigned int cur = GetCurrentCommandType();
    if (cur == cmd->type)
    {
        columnHash = 0x7569547a;
    }
    if (mode == -1)
    {
        mode = 0;
        C2DASource *t = g_rules->gdaStore->FindTable(0x5e);
        if (t != 0)
        {
            t->GetIntByRowId(cmd->type, columnHash, &mode);
        }
    }
    bool shapechange = false;
    CCCreature *creature = GetCreature();
    if (creature != 0 && mode == 3)
    {
        int obj = cmd->data->GetObject(0);
        CCCreature *self = GetCreature();
        shapechange = obj != self->combatData->attackTargetId;
    }
    switch (mode)
    {
    case 1:
        ForScript_ClearAllCommands(false, false);
        break;
    case 2:
        ForScript_ClearAllCommands(true, false);
        break;
    case 3:
        ForScript_ClearAllCommands(shapechange, false);
        break;
    }
    if (where == 1)
    {
        commandQueue.push_front(command);
    }
    else
    {
        commandQueue.push_back(command);
    }
    creature = GetCreature();
    if (creature != 0 && cmd->type == 0x19)
    {
        int v = cmd->data->GetInteger(0);
        creature = GetCreature();
        creature->stats.Get()->CheckModalAbilities(0, v, 0);
    }
    return 1;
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

// From src/Game/0x0073CF50_SubActionPool_Grow.cpp
// FUNCTION: 0x0073CF50
template <> bool ChunkPool<SubAction>::Grow(unsigned int count)
{
    if (count <= 1)
    {
        count = 1;
    }
    SubAction *p = (SubAction *)::operator new(count << 5);
    if (p == 0)
    {
        return false;
    }
    chunks.push_back((void *)p);
    unsigned int used = records.size();
    records.resize(used + count);
    for (unsigned int i = 0; i < count; i++, p = (SubAction *)((char *)p + 0x20))
    {
        *records.GetOrDefault(used + i) = p;
    }
    return true;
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

// From src/Game/0x0073D230_SubActionPool_AllocateSubAction.cpp
// FUNCTION: 0x0073D230
template <> SubAction *ChunkPool<SubAction>::Acquire()
{
    SubAction *result = 0;
    Multithreading::ScopedLock lock(&mutex, false);
    if (lock.Lock(-1))
    {
        unsigned int count = records.size();
        unsigned int idx = usedCount;
        if (idx < count)
        {
            usedCount = idx + 1;
            result = *records.GetOrDefault(idx);
        }
        else
        {
            if (count <= 1)
            {
                count = 1;
            }
            if (Grow(count))
            {
                idx = usedCount;
                usedCount = idx + 1;
                result = *(SubAction **)records.GetAt(idx);
            }
        }
        lock.Unlock();
    }
    return result;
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

// From src/Game/0x0073D470_SubActionPool_New.cpp
// FUNCTION: 0x0073D470
SubAction *SubActionPool::New()
{
    SubAction *sub = Acquire();
    if (sub != 0)
    {
        new (sub) SubAction();
    }
    return sub;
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
