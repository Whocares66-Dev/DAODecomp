#include "ScriptCommand.h"
#include <windows.h>

class WorldMap;

#include "CClientExoApp.h"


#include "WorldMap.h"





// FUNCTION: 0x00664FD0
int ScriptCommand::OPENPRIMARYWORLDMAP(int, int)
{
    WorldMap* w = g_clientExoApp->GetWorldMap();
    if (w != 0) {
        w->ForScript_OpenPrimaryWorldMap();
    }
    return 0;
}
