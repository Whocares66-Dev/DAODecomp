#include "Renderer/FBIBindTarget.h"
#include "Renderer/FrameBufferEffects.h" // verified class header (tools/adopt.py)
#include "D3DDriver/D3DGraphicsDriverManager.h"

namespace Renderer
{
void SetRenderTarget(void *view, unsigned int slot);
}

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
