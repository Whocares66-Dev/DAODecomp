#include "CClientExoApp.h"
#include "GameModeController.h"
#include "GameModeMovie.h"
#include "ECBase/ECString.h"
#include "ScriptCommand.h"
#include "CVirtualMachine.h"

// FUNCTION: 0x0065ECB0
int ScriptCommand::PLAYMOVIE(int, int)
{
    ECBase::ECString name;
    if (g_pVirtualMachine->StackPopResource(&name) == 0)
        return -639;
    GameModeController* ctl = g_clientExoApp->gameModeController;
    GameModeMovie* movie = static_cast<GameModeMovie*>(ctl->modes[10]);
    movie->PlayMovie(&ECBase::ECString(name));
    return 0;
}
