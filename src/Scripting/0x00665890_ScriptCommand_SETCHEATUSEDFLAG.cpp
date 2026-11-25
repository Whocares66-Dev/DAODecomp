#include "ScriptCommand.h"
class SaveGame {
public:
    void ForScript_SetCheatUsedFlag();
};

#include "CClientExoApp.h"





// FUNCTION: 0x00665890
int ScriptCommand::SETCHEATUSEDFLAG(int, int)
{
    SaveGame* s = g_clientExoApp->saveGame;
    if (s != 0) {
        s->ForScript_SetCheatUsedFlag();
    }
    return 0;
}
