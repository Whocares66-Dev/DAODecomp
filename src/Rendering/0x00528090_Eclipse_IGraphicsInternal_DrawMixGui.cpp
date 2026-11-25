namespace Stub {
class Holder {
public:
    void* GetDword_0x0(int);
};
}

namespace SmartData {
class Attribute {
public:
    void* Get();
};
}

namespace Renderer {
void* __stdcall GetViewState(int);
}

#include "Eclipse/IGraphicsInternal.h"
typedef void (__thiscall *VFnA)(void* self, void* a);
typedef void (__thiscall *VFnB)(void* self, void* a, void* b);

// FUNCTION: 0x00528090
void Eclipse::IGraphicsInternal::DrawMixGui(const void* arg)
{
    void** vt = *(void***)renderThreadDriver;
    void* h = ((Stub::Holder*)arg)->GetDword_0x0(0);
    void* v = ((SmartData::Attribute*)h)->Get();
    ((VFnA)vt[0x11c / 4])(renderThreadDriver, v);

    void** vt2 = *(void***)objD;
    void* vs = Renderer::GetViewState(1);
    ((VFnB)vt2[8 / 4])(objD, objE, vs);

    vt = *(void***)renderThreadDriver;
    ((VFnB)vt[0x11c / 4])(renderThreadDriver, 0, 0);
}
