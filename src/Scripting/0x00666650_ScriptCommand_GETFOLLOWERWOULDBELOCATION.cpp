#include <windows.h>
#include <xmmintrin.h>

__declspec(align(16)) struct Vec4 {
    float x, y, z, w;
};

class CCreature {
public:
    int pad0[0x130 / 4];
    Vec4 pos130;
    int pad1[(0x254 - 0x140) / 4];
    int unk254;
};

class CCParty {
public:
    bool GetFollowerFormationPositionForControlled(float* a, unsigned int b);
};

class CClientExoApp {
public:
    CCParty* GetParty();
    CCreature* GetControlledCreature();
};

extern CClientExoApp* g_clientExoApp;

class CVirtualMachine {
public:
    int StackPopObject(void* out);
    int StackPushEngineStructure(int a, int b);
};

extern CVirtualMachine* g_pVirtualMachine;

class CScriptLocation {
public:
    CScriptLocation();
    ~CScriptLocation();
    Vec4 a;
    Vec4 b;
    int c;
    int pad[3];
};

class ScriptCommand {
public:
    int GETFOLLOWERWOULDBELOCATION(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x00666650
int ScriptCommand::GETFOLLOWERWOULDBELOCATION(int, int)
{
    float* a = (float*)-1;
    if (g_pVirtualMachine->StackPopObject(&a) == 0)
        return -639;
    Vec4 v;
    v.x = 0.0;
    v.y = 0.0;
    v.z = 0.0;
    bool ok = g_clientExoApp->GetParty()->GetFollowerFormationPositionForControlled(a, (unsigned int)&v);
    CScriptLocation* loc = new CScriptLocation();
    if (ok) {
        CCreature* c = g_clientExoApp->GetControlledCreature();
        loc->c = c->unk254;
        *(__m128*)&loc->a = *(__m128*)&v;
        *(__m128*)&loc->b = *(__m128*)&c->pos130;
    }
    if (g_pVirtualMachine->StackPushEngineStructure(1, (int)loc) == 0)
        return -638;
    delete loc;
    return 0;
}
