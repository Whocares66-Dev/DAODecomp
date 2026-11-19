#include <windows.h>

class CCObject {
public:
    virtual int V0();
    virtual int V1();
    virtual int V2();
    virtual int V3();
    virtual char* V4();
};

class CClientExoApp {
public:
    CCObject* GetObjectById(unsigned int id);
};

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* value);
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int ISHERO(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x00660A20
int ScriptCommand::ISHERO(int, int)
{
    unsigned int objId;
    CCObject* obj;
    if (g_pVirtualMachine->StackPopObject(&objId) == 0)
        return -639;
    int r = 0;
    obj = g_clientExoApp->GetObjectById(objId);
    if (obj != 0) {
        if (obj->V4() != 0) {
            char* p = obj->V4();
            if (p[0x7d4] == 1)
                r = 1;
        }
    }
    return g_pVirtualMachine->StackPushInteger(r) != 0 ? 0 : -638;
}
