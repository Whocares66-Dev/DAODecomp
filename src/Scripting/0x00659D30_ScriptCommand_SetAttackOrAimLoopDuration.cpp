#include <windows.h>

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* value);
    int StackPopFloat(float* value);
};

extern CVirtualMachine* g_pVirtualMachine;

struct CreatureExtra {
    int pad[0x18];
    int unk60;
    int unk64;
};

class CClientCreature {
public:
    int pad[0x318];
    CreatureExtra* extra;
};

class CClientExoApp {
public:
    CClientCreature* GetCreatureById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int SETATTACKORAIMLOOPDURATION(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x00659D30
int ScriptCommand::SETATTACKORAIMLOOPDURATION(int a, int)
{
    unsigned int obj = 0xffffffff;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    float fv = 65505.0f;
    if (g_pVirtualMachine->StackPopFloat(&fv) == 0)
        return -639;
    int v = (int)(fv * 1000.0);
    CClientCreature* c = g_clientExoApp->GetCreatureById(obj);
    if (c != 0) {
        switch (a) {
        case 0x161:
            c->extra->unk64 = v;
            break;
        case 0x18a:
            c->extra->unk60 = v;
            break;
        }
    }
    return 0;
}
