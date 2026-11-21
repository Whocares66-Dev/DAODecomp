#include "../../include/Renderer/FBIDumpRenderTarget.h"

namespace std {
template<class T> struct basic_string_stub {};
}

namespace Renderer {
struct DumpQuad {
    int a, b, c, d;
};
}

namespace Renderer {
class DumpDevice {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5(void* buf, int two, DumpQuad q, int zero);
};
}

// From src/Rendering/0x0045D8C0_Renderer_FBIDumpRenderTarget_FBIDumpRenderTarget.cpp
// FUNCTION: 0x0045D8C0
Renderer::FBIDumpRenderTarget::FBIDumpRenderTarget(void* target, void* path)
{
    if (target != 0) {
        this->unkC = (int)target;
        this->name = *(std::wstring*)path;
        this->unk4 = 1;
    }
}

// From src/Rendering/0x0045D950_Renderer_FBIDumpRenderTarget_FBIDumpRenderTarget.cpp
// FUNCTION: 0x0045D950
Renderer::FBIDumpRenderTarget::~FBIDumpRenderTarget()
{
}

// From src/Rendering/0x0045F5B0_Renderer_FBIDumpRenderTarget_Execute.cpp
// FUNCTION: 0x0045F5B0
void Renderer::FBIDumpRenderTarget::Execute()
{
    if (this->unk4 != 0) {
        Renderer::DumpDevice* dev = *(Renderer::DumpDevice**)((char*)this->unkC + 0x54);
        Renderer::DumpQuad q;
        q.a = 0;
        q.b = 0;
        q.c = 0;
        q.d = 0;
        void* buf;
        if ((unsigned)this->name.pad[6] >= 8) {
            buf = (void*)this->name.pad[1];
        } else {
            buf = (void*)&this->name.pad[1];
        }
        dev->Slot5(buf, 2, q, 0);
    }
}




