#include <windows.h>

struct SubmitDriver {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void Release(void* handle);
};

SubmitDriver* GetSubmitDriver();

namespace Renderer {
class FrameBufferInstruction {
public:
    virtual ~FrameBufferInstruction() {}
    virtual void Execute() = 0;
    virtual void Refresh();
};

class FBIBindTarget : public FrameBufferInstruction {
public:
    int unk4[5];
    void* field18;
    virtual ~FBIBindTarget();
    virtual void Execute();
    virtual void Refresh();
};
}

// FUNCTION: 0x0045D7E0
Renderer::FBIBindTarget::~FBIBindTarget()
{
    if (field18 != 0) {
        GetSubmitDriver()->Release(field18);
        field18 = 0;
    }
}
