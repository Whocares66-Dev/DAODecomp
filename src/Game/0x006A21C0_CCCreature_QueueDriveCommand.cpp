#include <xmmintrin.h>

namespace Math {
struct __declspec(align(16)) Vector4f {
    float x, y, z, w;
};
}

class CDataArrays {
public:
    CDataArrays();
    virtual ~CDataArrays();
    void* fields[7];
    void SetVector(unsigned int index, Math::Vector4f* value);
    void SetFloat(unsigned int index, float value);
    void SetFlag(unsigned int index, unsigned int value);
};

class Command {
public:
    void SetType(unsigned char t);
    int unk0;
    CDataArrays* data;      // +4
    int unk8;
    int isStatic;           // +0xc
    int playerIssued;       // +0x10
};

class CommandPool {
public:
    Command* New();
};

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
    bool QueueCommand(Command* cmd, int a, int b);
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
    ((CCObject*)this)->QueueCommand(cmd, 0, -1);
    return 1;
}
