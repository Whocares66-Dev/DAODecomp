#include "ScriptCommand.h"
#include <windows.h>

#include "WorldMap.h"


class CClientExoApp {
public:
    WorldMap* GetWorldMap();
};

extern CClientExoApp* g_clientExoApp;



// FUNCTION: 0x00664FF0
int ScriptCommand::CLOSEPRIMARYWORLDMAP(int, int)
{
    WorldMap* wm = g_clientExoApp->GetWorldMap();
    if (wm != 0) {
        wm->ForScript_ClosePrimaryWorldMap();
    }
    return 0;
}
