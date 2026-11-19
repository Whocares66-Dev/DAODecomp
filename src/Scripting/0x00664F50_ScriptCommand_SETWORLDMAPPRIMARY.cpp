#include <windows.h>

class CVirtualMachine {
public:
    int StackPopObject(void** out);
};

class WorldMap;

class ScriptBackend {
public:
    void ForScript_SetWorldMapPrimary(void* obj);
};

class CClientExoApp {
public:
    WorldMap* GetWorldMap();
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int SETWORLDMAPPRIMARY(int, int);
};

// FUNCTION: 0x00664F50
int ScriptCommand::SETWORLDMAPPRIMARY(int, int)
{
    void* obj;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    WorldMap* wm = g_clientExoApp->GetWorldMap();
    if (wm != 0)
        ((ScriptBackend*)wm)->ForScript_SetWorldMapPrimary(obj);
    return 0;
}
