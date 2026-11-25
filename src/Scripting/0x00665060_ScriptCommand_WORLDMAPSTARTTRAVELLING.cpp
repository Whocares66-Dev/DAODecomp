#include "ECBase/ECString.h"
#include "CVirtualMachine.h"
#include <windows.h>



class WorldMap {
public:
    void StartTravelling(ECBase::ECString* area, ECBase::ECString* waypoint, void* startPin);
};

class CClientExoApp {
public:
    void* GetMapLocationById(unsigned int id);
    WorldMap* GetWorldMap();
};
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int WORLDMAPSTARTTRAVELLING(int, int);
};

// FUNCTION: 0x00665060
int ScriptCommand::WORLDMAPSTARTTRAVELLING(int, int argc)
{
    ECBase::ECString a;
    ECBase::ECString b;
    int obj;
    if (g_pVirtualMachine->StackPopString(&a) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(&b) == 0)
        return -639;
    obj = -1;
    if (argc > 2 && g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    void* startPin = g_clientExoApp->GetMapLocationById(obj);
    WorldMap* map = g_clientExoApp->GetWorldMap();
    if (map != 0)
        map->StartTravelling(&a, &b, startPin);
    return 0;
}
