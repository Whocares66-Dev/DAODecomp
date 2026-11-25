#include "CVirtualMachine.h"
#include <windows.h>



class WorldMap {
public:
    void ForScript_SetWorldMapGuiStatus(int value);
};

class CClientExoApp {
public:
    WorldMap* GetWorldMap();
};
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int SETWORLDMAPGUISTATUS(int, int);
    int unk0;
};

// FUNCTION: 0x00664EB0
int ScriptCommand::SETWORLDMAPGUISTATUS(int, int)
{
    int value;
    if (g_pVirtualMachine->StackPopInteger(&value) == 0)
        return -639;
    WorldMap* wm = g_clientExoApp->GetWorldMap();
    if (wm != 0)
        wm->ForScript_SetWorldMapGuiStatus(value);
    return 0;
}
