#include <windows.h>

namespace std {
class wstring {
public:
    wchar_t unk0[10];
    unsigned size;
    int unk1;
    wstring();
    ~wstring();
    wstring& operator=(const wstring& other);
};
}

class EngineStructure {
public:
    virtual void Destroy(int freeMemory);
    int unk4[10];
    std::wstring name;
};

class AIMaster {
public:
    int AddEventDeltaTime(int days, int ms, int a3, int a4, int a5, int a6);
};

namespace EC {
class WorldTimer {
public:
    int SecondsToDays(float seconds);
    int SecondsToDayMilliseconds(float seconds);
};
}

class CClientExoApp {
public:
    unsigned int GetGameObjectById(int id);
    int pad0[0x35];
    EC::WorldTimer* worldTimer;
    int pad1[(0x1ac - 0xd8) / 4];
    AIMaster* aiMaster;
};

class CVirtualMachine {
public:
    int StackPopFloat(float* out);
    int StackPopObject(int* out);
    int StackPopEngineStructure(int a, int* out);
    int StackPopString(std::wstring* out);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int DELAYEVENT(int, int);
    int unk0;
    int mode;
    int unk8;
};

// FUNCTION: 0x00657F30
int ScriptCommand::DELAYEVENT(int, int argc)
{
    float seconds;
    int objId;
    EngineStructure* obj;
    if (g_pVirtualMachine->StackPopFloat(&seconds) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopObject(&objId) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopEngineStructure(0, (int*)&obj) == 0)
        return -639;
    std::wstring name;
    if (argc >= 4) {
        if (g_pVirtualMachine->StackPopString(&name) == 0)
            return -639;
    }
    unsigned int id = g_clientExoApp->GetGameObjectById(objId);
    AIMaster* ai = 0;
    if (id != 0)
        ai = g_clientExoApp->aiMaster;
    if (id == 0 || ai == 0) {
        if (obj != 0) {
            obj->Destroy(1);
            obj = 0;
        }
    } else {
        if (name.size != 0 && obj != 0)
            obj->name = name;
        EC::WorldTimer* wt = g_clientExoApp->worldTimer;
        int days = wt->SecondsToDays(seconds);
        wt = g_clientExoApp->worldTimer;
        int ms = wt->SecondsToDayMilliseconds(seconds);
        ai->AddEventDeltaTime(days, ms, this->unk8, objId, 10, (int)obj);
        obj = 0;
    }
    return 0;
}
