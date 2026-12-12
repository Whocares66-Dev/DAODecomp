// The original translation unit of the object 0x0073C5E0..0x0073D4E0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

// CCObject command queue methods (0x0073C5E0..0x0073D4D0) plus CCCreature::ForScript_IsConjuring (0x0073C7B0).
#include "PCH/GamePCH.h"
#include "CCObject.h"
#include "CCCreature.h"
#include "CClientExoApp.h"
#include "AIMaster.h"
#include "CSCommandHandler.h"
#include "CSSubActionHandler.h"
#include "CurrentActionQueue.h"
#include "Command.h"
#include "SubAction.h"
#include "CDataArrays.h"
#include "CRules.h"
#include "GdaStore.h"
#include "C2DASource.h"
#include "WideStringStream.h"
#include "CommandParameterBlock.h"
#include "Game/ScriptConstants.h"
#include "Math/Vector4f.h"
#include "ObjectTimer.h"
#include "CCCombatData.h"
#include "CCCreatureStats.h"
#include "CScriptEvent.h"

extern CRules *g_rules;

static inline int MaxInt(int a, int b)
{
    return a < b ? b : a;
}

typedef Core::ListQueue<Command *>::Cursor CommandCursor;
typedef Core::ListQueue<SubAction *>::Cursor SubActionCursor;

// The queues construct their cursors and insert commands and subactions out of line.
template __declspec(noinline) std::pair<std::list<Command *>::iterator, bool>::pair();
template __declspec(noinline) std::pair<std::list<SubAction *>::iterator, bool>::pair();
template __declspec(noinline) void std::list<Command *>::push_front(Command *const &);
template __declspec(noinline) void std::list<Command *>::push_back(Command *const &);
template __declspec(noinline) void std::list<SubAction *>::push_front(SubAction *const &);
template __declspec(noinline) void std::list<SubAction *>::push_back(SubAction *const &);

// ChunkPool<SubAction>::Grow calls resize(count) at 0x0063D330.
template __declspec(noinline) void std::vector<SubAction *>::resize(size_type);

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

// FUNCTION: 0x0073C620 ECBase::ECDynArray<SubAction *>::At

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
Command *CCObject::GetCommandByIndex(unsigned short index)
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
                return cmd;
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

// FUNCTION: 0x0073C810 ChunkPool<SubAction>::Release

// From src/Game/0x0073C930_CCObject_ForScript_ClearAllCommands.cpp
// FUNCTION: 0x0073C930
void CCObject::ForScript_ClearAllCommands(bool hard, bool andStatic)
{
    CSCommandHandler *h = g_clientExoApp->aiMaster->commandHandler;
    CommandCursor it;
    Command *item = *commandQueue.GetFirst(&it);
    while (it.second == true)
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
    ClearCurrentCommand(ScriptConst::COMMAND_FAILED_COMMAND_CLEARED, 0, hard, andStatic);
}

// From src/Game/0x0073C9E0_CCObject_ForScript_RemoveCommand.cpp
// FUNCTION: 0x0073C9E0
void CCObject::ForScript_RemoveCommand(short commandId)
{
    CommandCursor it;
    Command *cur = GetCurrentCommand();
    const unsigned short sequence = commandId;
    if (cur != 0 && cur->sequence == sequence)
    {
        ClearCurrentCommand(ScriptConst::COMMAND_FAILED_COMMAND_CLEARED, 0, 1, 0);
        return;
    }
    for (Command *cmd = *commandQueue.GetFirst(&it); cmd != 0; cmd = *commandQueue.GetNext_0xC(&it))
    {
        if (cmd->sequence == sequence)
        {
            commandQueue.erase(&it);
            g_clientExoApp->aiMaster->commandHandler->pool.Release(&cmd);
            return;
        }
    }
}

// From src/Game/0x0073CA90_CCObject_ForScript_RemoveCommandByIndex.cpp
// FUNCTION: 0x0073CA90
void CCObject::ForScript_RemoveCommandByIndex(unsigned short index)
{
    CommandCursor it;
    Command *item = *commandQueue.GetFirst(&it);
    unsigned int idx = 0;
    if (item != 0)
    {
        do
        {
            if (idx == index)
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
void CCObject::SetPreviousCommand(Command *command)
{
    if (previousCommand != 0)
        g_clientExoApp->aiMaster->commandHandler->pool.Release(&previousCommand);
    previousCommand = command;
}

// From src/Game/0x0073CB60_CCObject_RunCurrentCommand.cpp
// FUNCTION: 0x0073CB60
int CCObject::RunCurrentCommand(int a, int b, unsigned int dt)
{
    AIMaster *ai = g_clientExoApp->aiMaster;
    CSSubActionHandler *handler = ai->subActionHandler;
    int result = ScriptConst::COMMAND_SUCCESSFUL;
    int elapsed = 0;
    SubActionCursor cursor;
    Core::ListQueue<SubAction *> *list = &currentActionQueue->subActions;
    SubAction **entry = list->GetFirst(&cursor);
    SubAction *action = *entry;
    if (cursor.second != true)
        return result;
    do
    {
        if (action)
        {
            int delay = action->startDelayMs;
            if (delay > 0 && action->durationMs > 0)
            {
                int start = delay;
                if (delay <= elapsed)
                    start = elapsed;
                elapsed = start;
                int remaining = delay - dt;
                action->SetStartDelayMs(MaxInt(remaining, 0));
            }
            if (elapsed < dt && action->startDelayMs == 0)
            {
                int duration = action->durationMs;
                if (duration > 0 && action->elapsedMs < duration)
                {
                    unsigned int actionElapsed = action->elapsedMs;
                    unsigned int endTime = duration - actionElapsed + elapsed;
                    if (endTime >= dt)
                        endTime = dt;
                    action->elapsedMs -= elapsed;
                    action->elapsedMs += endTime;
                    elapsed = endTime;
                }
                currentActionQueue->running = action;
                result = ai->subActionHandler->Execute(this, action);
                currentActionQueue->running = 0;
                if (currentActionQueue->clearedWhileRunning)
                {
                    result = ScriptConst::COMMAND_FAILED_COMMAND_CLEARED;
                    currentActionQueue->clearedWhileRunning = 0;
                }
                else if (result == 0)
                {
                    elapsed = dt;
                    goto next;
                }
                currentActionQueue->RemoveSubAction(action);
                SubAction *completed = action;
                handler->pool.Release(&completed);
                if (result != ScriptConst::COMMAND_SUCCESSFUL)
                    return result;
                list = &currentActionQueue->subActions;
                entry = list->GetFirst(&cursor);
                action = *entry;
                continue;
            }
        }
    next:
        entry = currentActionQueue->subActions.GetNext_0xC(&cursor);
        action = *entry;
    } while (cursor.second == true);
    return result;
}

// FUNCTION: 0x0073CD10
int CCObject::AddCommand(Command *command, int where, int mode)
{
    if (command == 0)
    {
        return 0;
    }
    int playerIssued = command->playerIssued;
    if (playerIssued != 0)
    {
        CScriptEvent *ev = new CScriptEvent();
        ev->type = ScriptConst::EVENT_TYPE_PLAYER_COMMAND_ADDED;
        ev->creator = CGameObject_data.Get();
        ev->SetObject(0, CGameObject_data.Get());
        ev->SetInteger(0, command->type);
        RunEventScript(ev);
    }
    unsigned int columnHash = 0xed36668a;
    int cur = GetCurrentCommandType();
    if (cur == command->type)
    {
        columnHash = 0x7569547a;
    }
    if (mode == -1)
    {
        mode = ScriptConst::COMMAND_ADDBEHAVIOR_DONTCLEAR;
        C2DASource *t = g_rules->gdaStore->FindTable(0x5e);
        if (t != 0)
        {
            t->GetIntByRowId(command->type, columnHash, &mode);
        }
    }
    bool targetChanged = false;
    CCCreature *creature = GetCreature();
    if (creature != 0 && mode == 3)
    {
        int obj = command->data->GetObject(0);
        CCCreature *self = GetCreature();
        targetChanged = obj != self->combatData->attackTargetId;
    }
    switch (mode)
    {
    case ScriptConst::COMMAND_ADDBEHAVIOR_SOFTCLEAR:
        ForScript_ClearAllCommands(false, false);
        break;
    case ScriptConst::COMMAND_ADDBEHAVIOR_HARDCLEAR:
        ForScript_ClearAllCommands(true, false);
        break;
    case 3:
        ForScript_ClearAllCommands(targetChanged, false);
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
    if (creature != 0 && command->type == ScriptConst::COMMAND_TYPE_USE_ABILITY)
    {
        int ability = command->data->GetInteger(0);
        creature = GetCreature();
        creature->stats.Get()->CheckModalAbilities(0, ability, 0);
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

// FUNCTION: 0x0073CF50 ChunkPool<SubAction>::Grow

// From src/Game/0x0073D000_CCObject_QueueNewCommand.cpp
// FUNCTION: 0x0073D000
int CCObject::QueueNewCommand(int type, CDataArrays *data, int where, int isStatic, int playerIssued, int mode,
                              unsigned char signalComplete)
{
    Command *cmd = g_clientExoApp->aiMaster->commandHandler->NewCommand();
    cmd->SetType(type);
    cmd->data = data;
    cmd->isStatic = isStatic;
    cmd->signalComplete = signalComplete;
    cmd->playerIssued = playerIssued;
    AddCommand(cmd, where, mode);
    return 1;
}

// From src/Game/0x0073D060_CCObject_QueuePlayerCommand.cpp
// FUNCTION: 0x0073D060
void CCObject::QueuePlayerCommand(int type, CDataArrays *data, int where)
{
    QueueNewCommand(type, data, where, 0, 1, -1, 1);
}

// From src/Game/0x0073D080_CCObject_QueueJumpToLocation.cpp
// FUNCTION: 0x0073D080
int CCObject::QueueJumpToLocation(Math::Vector4f *position, int area, int flag, int where, int isStatic)
{
    CDataArrays *data = new CDataArrays();
    data->SetVector(0, position);
    data->SetVector(1, &orientation);
    data->SetFlag(0, flag);
    data->SetObject(0, area);
    QueueNewCommand(ScriptConst::COMMAND_TYPE_JUMP_TO_LOCATION, data, where, isStatic, 0, -1, 1);
    return 1;
}

// From src/Game/0x0073D150_CCObject_QueuePlayAnimation.cpp
// FUNCTION: 0x0073D150
int CCObject::QueuePlayAnimation(CommandParameterBlock *block, int where, int isStatic, int mode)
{
    CDataArrays *data = new CDataArrays();
    data->SetInteger(0, block->animationId);
    data->SetInteger(7, block->playFlag);
    data->SetInteger(1, block->animationType);
    data->SetFloat(3, block->speed);
    data->SetString(0, &block->name);
    QueueNewCommand(ScriptConst::COMMAND_TYPE_PLAY_ANIMATION, data, where, isStatic, 0, mode, 1);
    return 1;
}

// FUNCTION: 0x0073D230 ChunkPool<SubAction>::Acquire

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
    int result = RunCurrentCommand(p1, p2, dt);
    if (result != ScriptConst::COMMAND_SUCCESSFUL && result != 0)
    {
        WideStringStream ss;
        unsigned long type = GetCurrentCommandType();
        ss << "Action Failed, Clearing Current Command: " << type;
        DebugTraceByTag(0x20, tagText, ss.str());
        ClearCurrentCommand(result, 1, 1, 0);
    }
}

// FUNCTION: 0x0073D470 ChunkPool<SubAction>::AcquireAndInit

// From src/Game/0x0073D4D0_CCObject_AddSubAction.cpp
// FUNCTION: 0x0073D4D0
void CCObject::AddSubAction(int type, CDataArrays *data, int front, unsigned char uninterruptible, int durationMs)
{
    CSSubActionHandler *handler = g_clientExoApp->aiMaster->subActionHandler;
    SubAction *subAction = handler->pool.AcquireAndInit();
    subAction->type = type;
    subAction->data = data;
    subAction->uninterruptible = uninterruptible;
    subAction->durationMs = durationMs;
    LinkSubAction(subAction, front);
}
