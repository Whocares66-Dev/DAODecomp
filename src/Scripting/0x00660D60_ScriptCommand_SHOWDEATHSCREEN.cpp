#include "CClientExoApp.h"
#include "CCParty.h"
#include "GameModeController.h"
#include "ScriptCommand.h"
#include "CVirtualMachine.h"

// FUNCTION: 0x00660D60
int ScriptCommand::SHOWDEATHSCREEN(int, int)
{
    int a = 0;
    if (g_pVirtualMachine->StackPopInteger(&a) == 0)
        return -639;
    g_clientExoApp->GetParty()->ForScript_ShowDeathScreen(a == 1);
    g_clientExoApp->gameModeController->SetGameMode(2, 0, 0);
    return 0;
}
