#include "ScriptCommand.h"
#include <windows.h>

#include "WorldMap.h"


#include "CClientExoApp.h"





// FUNCTION: 0x006651A0
int ScriptCommand::WORLDMAPCOMPLETERANDOMENCOUNTER(int, int)
{
    WorldMap* map = g_clientExoApp->GetWorldMap();
    if (map != 0) {
        map->ForScript_WorldMapCompleteRandomEncounter();
    }
    return 0;
}
