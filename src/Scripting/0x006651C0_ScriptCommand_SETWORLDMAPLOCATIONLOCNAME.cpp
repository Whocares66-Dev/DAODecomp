#include <windows.h>

#define STDWSTRING_GS_BUFFER
#include <LocString.h>


class MapLocation {
public:
    void SetLocName(void* update);
};

class CClientExoApp {
public:
    void* GetMapLocationById(unsigned int id);
};

class CVirtualMachine {
public:
    int StackPopInteger(int* value);
    int StackPopObject(unsigned int* value);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int SETWORLDMAPLOCATIONLOCNAME(int, int);
};

// FUNCTION: 0x006651C0
int ScriptCommand::SETWORLDMAPLOCATIONLOCNAME(int, int)
{
    unsigned int objId;
    unsigned int locId;
    if (g_pVirtualMachine->StackPopObject(&objId) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger((int*)&locId) == 0)
        return -639;
    MapLocation* loc = (MapLocation*)g_clientExoApp->GetMapLocationById(objId);
    if (loc != 0) {
        LocString name(locId);
        loc->SetLocName(&name);
    }
    return 0;
}
