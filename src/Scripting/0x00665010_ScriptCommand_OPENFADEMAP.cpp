#include "ScriptCommand.h"
#include <windows.h>

class WorldMap {
public:
    void ForScript_OpenFadeMap();
};

#include "CClientExoApp.h"





// FUNCTION: 0x00665010
int ScriptCommand::OPENFADEMAP(int, int)
{
    WorldMap* map = g_clientExoApp->GetWorldMap();
    if (map != 0) {
        map->ForScript_OpenFadeMap();
    }
    return 0;
}
