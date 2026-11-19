#include <windows.h>

class WorldMap {
public:
    void ForScript_WorldMapCompleteRandomEncounter();
};

class CClientExoApp {
public:
    WorldMap* GetWorldMap();
};

extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int WORLDMAPCOMPLETERANDOMENCOUNTER(int, int);
};

// FUNCTION: 0x006651A0
int ScriptCommand::WORLDMAPCOMPLETERANDOMENCOUNTER(int, int)
{
    WorldMap* map = g_clientExoApp->GetWorldMap();
    if (map != 0) {
        map->ForScript_WorldMapCompleteRandomEncounter();
    }
    return 0;
}
