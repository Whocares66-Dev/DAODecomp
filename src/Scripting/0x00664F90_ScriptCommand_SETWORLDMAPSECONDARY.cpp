#include <windows.h>

class CVirtualMachine {
public:
    int StackPopObject(void** outObject);
};

class WorldMap {
public:
    void ForScript_SetWorldMapSecondary(void* object);
};

class CClientExoApp {
public:
    WorldMap* GetWorldMap();
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int SETWORLDMAPSECONDARY(int, int);
};

// FUNCTION: 0x00664F90
int ScriptCommand::SETWORLDMAPSECONDARY(int, int)
{
    void* obj;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    WorldMap* worldMap = g_clientExoApp->GetWorldMap();
    if (worldMap != 0) {
        worldMap->ForScript_SetWorldMapSecondary(obj);
    }
    return 0;
}
