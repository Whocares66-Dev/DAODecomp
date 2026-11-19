#include <windows.h>

class ScriptBackend {
public:
    void ForScript_WorldMapCompleteRandomEncounter();
};

class CWorldMap;

class CClientExoApp {
public:
    CWorldMap* GetWorldMap();
};

extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int WORLDMAPCOMPLETERANDOMENCOUNTER(int, int);
};

// FUNCTION: 0x006651A0
int ScriptCommand::WORLDMAPCOMPLETERANDOMENCOUNTER(int, int)
{
    CWorldMap* map = g_clientExoApp->GetWorldMap();
    if (map != 0) {
        reinterpret_cast<ScriptBackend*>(map)->ForScript_WorldMapCompleteRandomEncounter();
    }
    return 0;
}
