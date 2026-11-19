#include <windows.h>

namespace std {
class wstring {
public:
    wchar_t pad[14];
    wstring();
    ~wstring();
};
}

class WorldMap {
public:
    void StartTravelling(std::wstring* area, std::wstring* waypoint, void* startPin);
};

class CClientExoApp {
public:
    void* GetMapLocationById(unsigned int id);
    WorldMap* GetWorldMap();
};

class CVirtualMachine {
public:
    int StackPopString(std::wstring* out);
    int StackPopObject(int* out);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int WORLDMAPSTARTTRAVELLING(int, int);
};

// FUNCTION: 0x00665060
int ScriptCommand::WORLDMAPSTARTTRAVELLING(int, int argc)
{
    std::wstring a;
    std::wstring b;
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
