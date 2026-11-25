#include "ScriptCommand.h"
#include <windows.h>

class WorldMap {
public:
    void ForScript_ClosePrimaryWorldMap();
};

#include "CClientExoApp.h"





// FUNCTION: 0x00664FF0
int ScriptCommand::CLOSEPRIMARYWORLDMAP(int, int)
{
    WorldMap* wm = g_clientExoApp->GetWorldMap();
    if (wm != 0) {
        wm->ForScript_ClosePrimaryWorldMap();
    }
    return 0;
}
