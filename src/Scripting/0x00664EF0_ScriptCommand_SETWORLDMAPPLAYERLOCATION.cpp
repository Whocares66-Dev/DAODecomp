#include <windows.h>

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* value);
};

extern CVirtualMachine* g_pVirtualMachine;

class MapObject {
public:
    unsigned char SetPlayerLocationByPinId(int pinId);
};

class CClientExoApp {
public:
    MapObject* GetMapObjectById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int SETWORLDMAPPLAYERLOCATION(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x00664EF0
int ScriptCommand::SETWORLDMAPPLAYERLOCATION(int, int)
{
    unsigned int a;
    int b;
    if (g_pVirtualMachine->StackPopObject(&a) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopObject((unsigned int*)&b) == 0)
        return -639;
    MapObject* m = g_clientExoApp->GetMapObjectById(a);
    if (m != 0)
        m->SetPlayerLocationByPinId(b);
    return 0;
}
