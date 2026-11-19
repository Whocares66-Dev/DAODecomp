#include <windows.h>
#include <dao_x87.h>

namespace Math {
    __declspec(align(16)) struct Vector4f { float x, y, z, w; };
}

class Command;

class CommandPool {
public:
    Command* New();
};

class CDataArrays {
public:
    char pad0[0x20];
    CDataArrays();
    void SetVector(unsigned int index, Math::Vector4f* value);
};

class Command {
public:
    void SetType(unsigned char t);
    int pad0;
    void* data;          // 0x04
    int pad1;
    int isStatic;        // 0x0C
};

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
    void QueueCommand(Command* cmd, int a, int b);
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
        Command* cmd = g_clientExoApp->aiMaster->commandHandler->New();
        cmd->SetType(0x29);
        cmd->data = arr;
        cmd->isStatic = 0;
        QueueCommand(cmd, 0, -1);
        result = true;
    }
    return result;
}
