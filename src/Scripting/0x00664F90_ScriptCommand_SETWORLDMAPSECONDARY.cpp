#include "CVirtualMachine.h"
#include <windows.h>



class WorldMap {
public:
    void ForScript_SetWorldMapSecondary(void* object);
};

class CClientExoApp {
public:
    WorldMap* GetWorldMap();
};
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int SETWORLDMAPSECONDARY(int, int);
};

// FUNCTION: 0x00664F90
int ScriptCommand::SETWORLDMAPSECONDARY(int, int)
{
    void* obj;
    if (g_pVirtualMachine->StackPopObject((int *)&obj) == 0)
        return -639;
    WorldMap* worldMap = g_clientExoApp->GetWorldMap();
    if (worldMap != 0) {
        worldMap->ForScript_SetWorldMapSecondary(obj);
    }
    return 0;
}
