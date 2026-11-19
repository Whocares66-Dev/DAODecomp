#include <windows.h>

class WorldMap {
public:
    void ForScript_OpenFadeMap();
};

class CClientExoApp {
public:
    WorldMap* GetWorldMap();
};

extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int OPENFADEMAP(int, int);
};

// FUNCTION: 0x00665010
int ScriptCommand::OPENFADEMAP(int, int)
{
    WorldMap* map = g_clientExoApp->GetWorldMap();
    if (map != 0) {
        map->ForScript_OpenFadeMap();
    }
    return 0;
}
