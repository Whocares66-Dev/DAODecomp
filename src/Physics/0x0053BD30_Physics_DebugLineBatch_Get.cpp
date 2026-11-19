#include <windows.h>

namespace D3DDriver {
class D3DGraphicsDriverManager {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual int vf1C();
    static D3DGraphicsDriverManager* Get();
};
}

void* operator_new(unsigned int size);

namespace Physics {
class DebugLineBatch {
public:
    int pad0[0x38 / 4];
    unsigned int usedLines;
    DebugLineBatch(int device);
    static DebugLineBatch* s_instance;
    static DebugLineBatch* Get();
};
}

// FUNCTION: 0x0053BD30
Physics::DebugLineBatch* Physics::DebugLineBatch::Get()
{
    if (s_instance == 0) {
        DebugLineBatch* p = new DebugLineBatch(
            D3DDriver::D3DGraphicsDriverManager::Get()->vf1C());
        s_instance = p;
    }
    return s_instance;
}
