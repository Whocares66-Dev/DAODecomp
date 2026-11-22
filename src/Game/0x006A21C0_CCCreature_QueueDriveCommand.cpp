#include <xmmintrin.h>

namespace Math {
struct __declspec(align(16)) Vector4f {
    float x, y, z, w;
};
}

// Command.h omits these three CDataArrays member declarations.
#define GetInteger(index) GetInteger(index); \
    void SetVector(unsigned int, Math::Vector4f*); \
    void SetFloat(unsigned int, float); \
    void SetFlag(unsigned int, int)
#define vector CommandSaveVector
#include "Command.h"
#undef vector
#undef GetInteger

// Isolate the pool header's abbreviated Command definition. Restore the
// full Command type before the header declares CommandPool::New().
#pragma push_macro("Command")
#define Command PoolCommandRecord
#define SetSequence __pragma(pop_macro("Command")) SetSequence
#include "CommandPool.h"
#undef SetSequence

class ExoSubObj {
public:
    char pad0[0x6c];
    CommandPool* pool;
};

class ClientExoApp {
public:
    char pad0[0x1ac];
    ExoSubObj* sub;
};

extern ClientExoApp* g_clientExoApp;

class CCObject {
public:
    bool AddCommand(Command* cmd, int a, int b);
};

class CCCreature {
public:
    char pad0[0x120];
    float position[4];            // 0x120
    int QueueDriveCommand(float x, float y, float z, bool playerIssued);
};

// FUNCTION: 0x006A21C0
int CCCreature::QueueDriveCommand(float x, float y, float z, bool playerIssued)
{
    CDataArrays* data = new CDataArrays();
    data->SetVector(0, (Math::Vector4f*)position);
    data->SetFloat(0, x);
    data->SetFloat(1, y);
    data->SetFloat(2, z);
    data->SetFlag(0, false);
    data->SetFlag(1, playerIssued);
    Command* cmd = g_clientExoApp->sub->pool->New();
    cmd->SetType(0x21);
    cmd->data = data;
    cmd->isStatic = 0;
    cmd->playerIssued = 1;
    ((CCObject*)this)->AddCommand(cmd, 0, -1);
    return 1;
}

