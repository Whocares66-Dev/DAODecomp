#include "ScriptCommand.h"
#include <windows.h>

class WorldMap;

class CClientExoApp {
public:
    WorldMap* GetWorldMap();
};

class WorldMap {
public:
    void ForScript_OpenPrimaryWorldMap();
};

extern CClientExoApp* g_clientExoApp;



// FUNCTION: 0x00664FD0
int ScriptCommand::OPENPRIMARYWORLDMAP(int, int)
{
    WorldMap* w = g_clientExoApp->GetWorldMap();
    if (w != 0) {
        w->ForScript_OpenPrimaryWorldMap();
    }
    return 0;
}
