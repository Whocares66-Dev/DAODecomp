#include <windows.h>

class WorldMap {
public:
    void ForScript_ClosePrimaryWorldMap();
};

class CClientExoApp {
public:
    WorldMap* GetWorldMap();
};

extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int CLOSEPRIMARYWORLDMAP(int, int);
};

// FUNCTION: 0x00664FF0
int ScriptCommand::CLOSEPRIMARYWORLDMAP(int, int)
{
    WorldMap* wm = g_clientExoApp->GetWorldMap();
    if (wm != 0) {
        wm->ForScript_ClosePrimaryWorldMap();
    }
    return 0;
}
