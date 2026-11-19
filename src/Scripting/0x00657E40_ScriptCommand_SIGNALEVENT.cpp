#include <windows.h>

class AIMaster;

class CVirtualMachine {
public:
    int StackPopObject(unsigned* out);
    int StackPopEngineStructure(int a, int* out);
    int StackPopInteger(int* value);
};

class VMStruct {
public:
    virtual void Notify(int v);
};

class AIMaster {
public:
    int AddEventDeltaTime(int days, int ms, int a3, int a4, int a5, int a6);
    void DeliverNow(int a, int b, int c, int d);
};

class CClientExoApp {
public:
    char pad0[0x1ac];
    AIMaster* aiMaster;
    unsigned int GetGameObjectById(int id);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int SIGNALEVENT(int, int);
    int unk0;
    int unk4;
    int unk8;
};

// FUNCTION: 0x00657E40
int ScriptCommand::SIGNALEVENT(int, int argc)
{
    unsigned int id;
    VMStruct* st;
    int flag = 0;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopEngineStructure(0, (int*)&st) == 0)
        return -639;
    if (argc > 2 && g_pVirtualMachine->StackPopInteger(&flag) == 0)
        return -639;
    if (g_clientExoApp->GetGameObjectById(id) != 0) {
        AIMaster* ai = g_clientExoApp->aiMaster;
        if (ai != 0) {
            if (flag == 0) {
                ai->AddEventDeltaTime(0, 0, this->unk8, id, 10, (int)st);
                return 0;
            }
            ai->DeliverNow(this->unk8, id, 10, (int)st);
            return 0;
        }
    }
    if (st != 0)
        st->Notify(1);
    return 0;
}
