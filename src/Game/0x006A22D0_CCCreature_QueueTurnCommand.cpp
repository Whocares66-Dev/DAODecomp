#include <windows.h>
#include <dao_x87.h>

namespace Math {
    __declspec(align(16)) struct Vector4f { float x, y, z, w; };
}

// Isolate the pool header's legacy auxiliary declarations.
#define Command CommandPoolHeaderCommand
#define vector CommandPoolHeaderVector
#include "CommandPool.h"  // verified class header (tools/adopt.py)
#undef vector
#undef Command

// Windows defines small as an RPC annotation. Restore the member spelling.
#pragma push_macro("small")
#undef small
// Supplement the header with the declaration used by SetVector's matched source.
#define GetInteger(...) GetInteger(__VA_ARGS__); void SetVector(unsigned int index, Math::Vector4f* value)
#include "Command.h"  // verified class header (tools/adopt.py)
#undef GetInteger
#pragma pop_macro("small")

class AIMaster {
public:
    char pad0[0x6C];
    CommandPool* commandHandler;   // 0x6C
};

class CClientExoApp {
public:
    char pad0[0x1AC];
    AIMaster* aiMaster;            // 0x1AC
};

extern CClientExoApp* g_clientExoApp;

class CCObject {
public:
    int GetCurrentCommandType();
    void AddCommand(Command* cmd, int a, int b);
};

class CCCreature : public CCObject {
public:
    int QueueTurnCommand(float angle);
};

// FUNCTION: 0x006A22D0
int CCCreature::QueueTurnCommand(float angle)
{
    unsigned char result = 0;
    if (GetCurrentCommandType() == 0)
    {
        float rad = (float)(-angle * 0.017453279346227646);
        float s, c;
        DAO_SinCos(rad, &s, &c);
        Math::Vector4f v;
        v.x = s;
        v.y = c;
        v.z = 0.0f;
        CDataArrays* arr = new CDataArrays();
        arr->SetVector(0, &v);
        Command* cmd = reinterpret_cast<Command*>(g_clientExoApp->aiMaster->commandHandler->New());
        cmd->SetType(0x29);
        cmd->data = arr;
        cmd->isStatic = 0;
        AddCommand(cmd, 0, -1);
        result = true;
    }
    return result;
}
