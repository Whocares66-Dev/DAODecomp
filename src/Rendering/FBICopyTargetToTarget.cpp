// The original translation unit of the object 0x0045D6F0..0x0045D7E0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "Renderer/FBICopyTargetToTarget.h"
#include "Graphics/GraphicsDriver.h"
#include "Renderer/FBICopyBackbufferToTarget.h"

namespace Graphics
{
class Driver
{
  public:
    virtual void unk0();
    virtual void unk1();
    virtual void unk2();
    virtual void unk3();
    virtual void unk4();
    virtual void unk5();
    virtual void unk6();
    virtual void unk7();
    virtual void unk8();
    virtual void unk9();
    virtual void unk10();
    virtual void unk11();
    virtual void unk12();
    virtual void unk13();
    virtual void unk14();
    virtual void unk15();
    virtual void unk16();
    virtual void unk17();
    virtual void unk18();
    virtual void unk19();
    virtual void unk20();
    virtual void unk21();
    virtual void unk22();
    virtual void unk23();
    virtual void unk24();
    virtual void unk25();
    virtual void unk26();
    virtual void unk27();
    virtual void unk28();
    virtual void unk29();
    virtual void unk30();
    virtual void unk31();
    virtual void unk32();
    virtual void unk33();
    virtual void unk34();
    virtual void unk35();
    virtual void unk36();
    virtual void unk37();
    virtual void unk38();
    virtual void unk39();
    virtual void unk40();
    virtual void unk41();
    virtual void unk42();
    virtual void unk43();
    virtual void unk44();
    virtual void unk45();
    virtual void unk46();
    virtual void unk47();
    virtual void unk48();
    virtual void unk49();
    virtual void unk50();
    virtual void unk51(void *target, int flags);
};

} // namespace Graphics

struct FBITargetObj
{
    int pad0[0x54 / 4];
    void *unk54;
};

// From
// src/Rendering/0x0045D6F0_Renderer_FBICopyTargetToTarget_FBICopyTargetToTarget.cpp
// FUNCTION: 0x0045D6F0
Renderer::FBICopyTargetToTarget::FBICopyTargetToTarget(RenderTargetObj *s, RenderTargetObj *d, int f)
    : FrameBufferInstruction(7)
{
    if (s != 0 && d != 0 && s->ready && d->ready)
    {
        this->dst = d;
        this->src = s;
        this->param = f;
        this->enabled = true;
    }
}

// From src/Rendering/0x0045D740_Renderer_FBICopyTargetToTarget_Execute.cpp
// FUNCTION: 0x0045D740
void Renderer::FBICopyTargetToTarget::Execute()
{
    if (this->enabled)
    {
        Graphics::GraphicsDriver *drv = Graphics::GetCurrentDriver();
        drv->StretchRect((void *)this->src->handle, (void *)this->dst->handle, 0, 0, this->param);
    }
}

// From
// src/Rendering/0x0045D780_Renderer_FBICopyBackbufferToTarget_FBICopyBackbufferToTarget.cpp
// FUNCTION: 0x0045D780
Renderer::FBICopyBackbufferToTarget::FBICopyBackbufferToTarget(void *target) : FrameBufferInstruction(8)
{
    if (target != 0)
    {
        unkC = target;
        unk4 = 1;
    }
}

// From src/Rendering/0x0045D7B0_Renderer_FBICopyBackbufferToTarget_Execute.cpp
// FUNCTION: 0x0045D7B0
void Renderer::FBICopyBackbufferToTarget::Execute()
{
    if (this->unk4 != 0)
    {
        Graphics::Driver *drv = (Graphics::Driver *)Graphics::GetCurrentDriver();
        drv->unk51(((FBITargetObj *)this->unkC)->unk54, 0);
    }
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void Renderer::FBICopyTargetToTarget::Refresh()
{}
