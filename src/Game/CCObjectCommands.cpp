// CCObject's command queueing. Kept apart from CCObject.cpp: AddCommand matches
// only where the bodies of RunEventScript and GetCurrentCommandType are not
// visible (in CCObject.cpp the compiler keeps the event pointer in a register).
#include <windows.h>
#include "CCObject.h"
#include "CCCreature.h"
#include "CCCombatData.h"
#include "CCCreatureStats.h"
#include "Command.h"
#include "CRules.h"
#include "GdaStore.h"
#include "C2DASource.h"
#include "CScriptEvent.h"

extern CRules *g_rules;

// The command queue's push_front (0x0073CCD0) and push_back (0x00698C30) are
// out of line in the exe.
template __declspec(noinline) void std::list<Command *>::push_front(Command *const &);
template __declspec(noinline) void std::list<Command *>::push_back(Command *const &);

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

// FUNCTION: 0x00694FE0
int CCObject::BlendLength(int lengthMs, float x)
{
    int v = 0x14;
    if ((-2.0 > x + 9.999999974752427e-07 || !(x - 9.999999974752427e-07 <= -2.0)) &&
        !(x + 9.999999974752427e-07 < -3.0) && (x - 9.999999974752427e-07 <= -3.0))
    {
        v = 5;
    }
    return (v * lengthMs) / 100;
}
