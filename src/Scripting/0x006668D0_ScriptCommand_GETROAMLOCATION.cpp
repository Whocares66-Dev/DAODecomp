#include <windows.h>
#include <xmmintrin.h>
#include "CScriptLocation.h"  // verified class header (tools/adopt.py)

__declspec(align(16)) struct Vec4 {
    float x;
    float y;
    float z;
    float w;
};

// Preserve the out-of-line destructor call used by this command.
namespace LocationDestruction {
    class CScriptLocation {
    public:
        ~CScriptLocation();
    };
}

class CClientCreature {
public:
    char pad0[0x254];
    unsigned int f254;
    char pad1[0xcd0 - 0x258];
    float fcd0;
    float fcd4;
    float fcd8;
};

class CClientExoApp {
public:
    CClientCreature* GetCreatureById(unsigned int id);
};

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* out);
    int StackPushEngineStructure(int a, int b);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int GETROAMLOCATION(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x006668D0
int ScriptCommand::GETROAMLOCATION(int, int)
{
    unsigned int id;
    CScriptLocation* loc = new CScriptLocation();
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    CClientCreature* c = g_clientExoApp->GetCreatureById(id);
    if (c != 0) {
        Vec4 v;
        loc->area = c->f254;
        v.x = c->fcd0;
        v.y = c->fcd4;
        v.z = c->fcd8;
        *(__m128*)&loc->position = *(__m128*)&v;
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = 0.0f;
        *(__m128*)&loc->orientation = *(__m128*)&v;
    }
    if (g_pVirtualMachine->StackPushEngineStructure(1, (int)loc) == 0)
        return -638;
    if (loc != 0) {
        reinterpret_cast<LocationDestruction::CScriptLocation*>(loc)->~CScriptLocation();
        operator delete(loc);
    }
    return 0;
}
