#include "CVirtualMachine.h"
#include <windows.h>



class WorldMap {
public:
    void ForScript_SetWorldMapPrimary(void* obj);
};

class CClientExoApp {
public:
    WorldMap* GetWorldMap();
};
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int SETWORLDMAPPRIMARY(int, int);
};

// FUNCTION: 0x00664F50
int ScriptCommand::SETWORLDMAPPRIMARY(int, int)
{
    void* obj;
    if (g_pVirtualMachine->StackPopObject((int *)&obj) == 0)
        return -639;
    WorldMap* wm = g_clientExoApp->GetWorldMap();
    if (wm != 0)
        wm->ForScript_SetWorldMapPrimary(obj);
    return 0;
}
