#include "ScriptCommand.h"
#include "IGUISystem.h"
#include "GUI/GUIChampionshipScoreboard.h"
#include "GUI/GUITournamentScoreboard.h"
#include "CVirtualMachine.h"
#include "CClientExoApp.h"
#include "CCModule.h"
#include "ArmyControl.h"

// FUNCTION: 0x00663380
int ScriptCommand::SETCHAMPIONSHIPSCOREBOARDENTRY(int, int)
{
    int id = -1;
    if (g_pVirtualMachine->StackPopInteger(&id) == 0)
        return -639;
    ECBase::ECString s;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return -639;
    int a = 0;
    if (g_pVirtualMachine->StackPopInteger(&a) == 0)
        return -639;
    int b = 0;
    if (g_pVirtualMachine->StackPopInteger(&b) == 0)
        return -639;
    IGUISystem* gui = g_clientExoApp->guiSystem;
    if (gui != 0) {
        GUI::GUIChampionshipScoreboard* sb = static_cast<GUI::GUIChampionshipScoreboard*>(gui->Scene(0x19));
        if (sb != 0) {
            typedef void (GUI::GUIChampionshipScoreboard::*SetEntry)(unsigned int, const ECBase::ECString&, bool, bool);
            SetEntry setEntry = reinterpret_cast<SetEntry>(&GUI::GUIChampionshipScoreboard::ForScript_SetChampionshipScoreboardEntry);
            (sb->*setEntry)(id, s, a != 0, b != 0);
        }
    }
    return 0;
}

// FUNCTION: 0x006634B0
int ScriptCommand::SETTOURNAMENTSCOREBOARDENTRY(int, int)
{
    int id = -1;
    if (g_pVirtualMachine->StackPopInteger(&id) == 0)
        return -639;
    ECBase::ECString s;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return -639;
    int a = 0;
    if (g_pVirtualMachine->StackPopInteger(&a) == 0)
        return -639;
    int b = 0;
    if (g_pVirtualMachine->StackPopInteger(&b) == 0)
        return -639;
    IGUISystem* gui = g_clientExoApp->guiSystem;
    if (gui != 0) {
        GUI::GUITournamentScoreboard* sb = static_cast<GUI::GUITournamentScoreboard*>(gui->Scene(0x1a));
        if (sb != 0) {
            typedef void (GUI::GUITournamentScoreboard::*SetEntry)(unsigned int, const ECBase::ECString&, bool, bool);
            SetEntry setEntry = reinterpret_cast<SetEntry>(&GUI::GUITournamentScoreboard::ForScript_SetTournamentScoreboardEntry);
            (sb->*setEntry)(id, s, a != 0, b != 0);
        }
    }
    return 0;
}

// FUNCTION: 0x00665AB0
int ScriptCommand::GETPLOTACTIONCOUNT(int, int)
{
    int value = 0;
    unsigned int id;
    if (g_pVirtualMachine->StackPopInteger((int*)&id) == 0)
        return -639;
    CCModule* module = g_clientExoApp->GetModule();
    ArmyControl* army = module->armyControl;
    if (army != 0)
        value = army->ForScript_GetPlotActionCount(id);
    return g_pVirtualMachine->StackPushInteger(value) != 0 ? 0 : -638;
}

// FUNCTION: 0x00665B20
int ScriptCommand::SETPLOTACTIONCOOLDOWN(int, int argc)
{
    int id;
    float cooldown;
    int a;
    int c;
    if (g_pVirtualMachine->StackPopInteger(&id) == 0)
        return -639;
    cooldown = 0.0f;
    if (g_pVirtualMachine->StackPopFloat(&cooldown) == 0)
        return -639;
    a = 0;
    if (g_pVirtualMachine->StackPopInteger(&a) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopObject(&c) == 0)
        return -639;
    ECBase::ECString s;
    if (argc >= 5) {
        if (g_pVirtualMachine->StackPopString(&s) == 0)
            return -639;
    }
    ArmyControl* backend = g_clientExoApp->GetModule()->armyControl;
    if (backend != 0) {
        backend->ForScript_SetPlotActionCooldown(id, cooldown, a, selfId, c, s);
    }
    return 0;
}
