#include <windows.h>
#include <new>
#undef small
// Isolate auxiliary declarations shared by the standalone headers.
#include "Command.h"  // verified class header (tools/adopt.py)
// The instance overload is the release entry used here; keep its verified symbol name.
#include "CommandPool.h"  // verified class header (tools/adopt.py)

struct Vector3 {
    float x, y, z;
    static void __cdecl FromAngle(float* out, float angle);
};

namespace Math { __declspec(align(16)) struct Vector4f { float x, y, z, w; }; }


class CVirtualMachine {
public:
    int StackPopFloat(float* value);
    int StackPushEngineStructure(int a, int b);
};

extern CVirtualMachine* g_pVirtualMachine;

class AIMaster {
public:
    int pad[0x6c / 4];
    CommandPool* commandHandler;
};

class CClientExoApp {
public:
    int pad[0x1ac / 4];
    AIMaster* aiMaster;
};

extern CClientExoApp* g_clientExoApp;


class ScriptCommand {
public:
    int COMMANDTURN(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x0066E9D0
int ScriptCommand::COMMANDTURN(int, int)
{
    float angle = 0.0f;
    if (g_pVirtualMachine->StackPopFloat(&angle) == 0)
        return -639;
    AIMaster* ai = g_clientExoApp->aiMaster;
    CommandPool* pool = ai->commandHandler;
    Command* cmd = 0;
    Command* held = 0;
    if (pool != 0) {
        cmd = reinterpret_cast<Command*>(pool->New());
        held = cmd;
        if (cmd != 0) {
            CDataArrays* d = new CDataArrays();
            Math::Vector4f v;
            Vector3::FromAngle(&v.x, angle);
            v.y = v.y * -1.0;
            d->SetVector(0, &v);
            cmd->data = d;
            cmd->SetType(0x29);
            cmd->isStatic = 0;
        }
    }
    if (g_pVirtualMachine->StackPushEngineStructure(2, (int)cmd) == 0)
        return -638;
    ((CommandPool*)this)->ReleaseCommand(reinterpret_cast<unsigned int*>(&held));
    return 0;
}
