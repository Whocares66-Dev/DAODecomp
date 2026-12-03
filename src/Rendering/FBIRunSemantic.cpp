// The original translation unit of the object 0x0045D7E0..0x0045D8C0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "Renderer/FBIBindTarget.h"
#include "Renderer/FrameBufferEffects.h" // verified class header (tools/adopt.py)
#include "D3DDriver/D3DGraphicsDriverManager.h"

namespace Renderer
{
void SetRenderTarget(void *view, unsigned int slot);

}

#include "Renderer/FBIRunSemantic.h"

namespace Renderer
{
class FBITargetSub
{
  public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
};

class FBITarget
{
  public:
    int pad0[0x15];
    FBITargetSub *sub;
};

} // namespace Renderer

// From src/Rendering/0x0045D7E0_Renderer_FBIBindTarget_FBIBindTarget.cpp
// FUNCTION: 0x0045D7E0
::Renderer::FBIBindTarget::~FBIBindTarget()
{
    if (field18 != 0)
    {
        Graphics::GetSubmitDriver()->DestroyViewport((Graphics::IViewport *)field18);
        field18 = 0;
    }
}

// From src/Rendering/0x0045E410_Renderer_FBIBindTarget_Execute.cpp
#define Slot1 GetW
#define Slot2 GetH
#undef Slot1
#undef Slot2
#define field18 refreshField18

// From src/Rendering/0x0045D850_Renderer_FBIRunSemantic_FBIRunSemantic.cpp
// FUNCTION: 0x0045D850
::Renderer::FBIRunSemantic::FBIRunSemantic(void *filter, void *semantic, void *target) : FrameBufferInstruction(11)
{
    if (semantic != 0 && filter != 0)
    {
        this->filter = filter;
        this->semantic = semantic;
        this->target = target;
        this->enabled = 1;
    }
}

// From src/Rendering/0x0045D890_Renderer_FBIRunSemantic_Execute.cpp
// FUNCTION: 0x0045D890
void ::Renderer::FBIRunSemantic::Execute()
{
    if (this->enabled != 0)
    {
        ::Renderer::FrameBufferEffects::DrawFilterQuad(this->filter, this->semantic);
        ::Renderer::FBITarget *t = (::Renderer::FBITarget *)this->target;
        if (t != 0)
        {
            t->sub->Slot6();
        }
    }
}
