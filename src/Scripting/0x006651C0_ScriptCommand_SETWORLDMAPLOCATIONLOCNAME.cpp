#include <windows.h>

namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    char data[0x1c];
};
}

class LocString {
public:
    LocString(unsigned int stringId);
    void* SetStringId(unsigned int stringId);
    unsigned char resolved;
    char pad0[3];
    unsigned int stringId;
    std::wstring text;
    unsigned char tlkFlag;
    unsigned char hasText;
    unsigned char isLiteral;
};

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
