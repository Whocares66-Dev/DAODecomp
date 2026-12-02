#include "Renderer/FBIBindBackBuffer.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "Graphics/GraphicsDriver.h"
#include "Graphics/RenderTarget.h"
#include "D3DDriver/D3DViewport.h"
#include "Renderer/FrameBufferEffects.h"

float Renderer::FrameBufferEffects::s_viewportScaleX = 1.0f;
float Renderer::FrameBufferEffects::s_viewportScaleY = 1.0f;
int ::Renderer::FrameBufferEffects::s_mainWidth;
int ::Renderer::FrameBufferEffects::s_mainHeight;

Graphics::RenderTarget *g_mainRenderTarget;

namespace Renderer
{
void __cdecl BindMainRenderTarget(unsigned char flag);
}

// From
// src/Rendering/0x0045E820_Renderer_FBIBindBackBuffer_FBIBindBackBuffer.cpp
// FUNCTION: 0x0045E820
Renderer::FBIBindBackBuffer::FBIBindBackBuffer(int viewportMode) : FrameBufferInstruction(9)
{
    this->field_0xD = viewportMode == 1;
    this->field_0x10 = 0;
    if (viewportMode == 1 || viewportMode == 2)
    {
        Graphics::GraphicsDriver *drv = (Graphics::GraphicsDriver *)Graphics::GetCurrentDriver();
        this->field_0x10 = drv->CreateViewport();
        float fVar8 = static_cast<D3DDriver::D3DViewport *>(g_mainRenderTarget->viewport)->GetMax();
        float fVar9 = static_cast<D3DDriver::D3DViewport *>(g_mainRenderTarget->viewport)->GetY();
        float fVar3 = ::Renderer::FrameBufferEffects::s_viewportScaleY;
        unsigned int iVar6 = g_mainRenderTarget->GetHeight();
        float fVar2 = ::Renderer::FrameBufferEffects::s_viewportScaleX;
        unsigned int iVar7 = g_mainRenderTarget->GetWidth();
        this->field_0x10->Set(::Renderer::FrameBufferEffects::s_mainWidth, ::Renderer::FrameBufferEffects::s_mainHeight,
                                (unsigned int)((float)iVar7 * fVar2), (unsigned int)((float)iVar6 * fVar3), fVar9,
                                fVar8);
    }
    this->enabled = 1;
}

// From src/Rendering/0x0045E9D0_Renderer_FBIBindBackBuffer_Execute.cpp
// FUNCTION: 0x0045E9D0
void Renderer::FBIBindBackBuffer::Execute()
{
    if (this->enabled == 0)
    {
        return;
    }
    ::Renderer::BindMainRenderTarget(this->field_0x10 == 0);
    if (this->field_0xD != 0)
    {
        float fVar7 = static_cast<D3DDriver::D3DViewport *>(g_mainRenderTarget->viewport)->GetMax();
        float fVar8 = static_cast<D3DDriver::D3DViewport *>(g_mainRenderTarget->viewport)->GetY();
        float fVar3 = FrameBufferEffects::s_viewportScaleY;
        unsigned int iVar4 = g_mainRenderTarget->GetHeight();
        float fVar2 = FrameBufferEffects::s_viewportScaleX;
        unsigned int iVar5 = g_mainRenderTarget->GetWidth();
        this->field_0x10->Set(FrameBufferEffects::s_mainWidth, FrameBufferEffects::s_mainHeight,
                                (unsigned int)((float)iVar5 * fVar2), (unsigned int)((float)iVar4 * fVar3), fVar8,
                                fVar7);
    }
    if (this->field_0x10 != 0)
    {
        Graphics::GraphicsDriver *p = D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver();
        p->ApplyViewport(this->field_0x10);
    }
}

// From src/Rendering/0x0045EB20_Renderer_FBIBindBackBuffer_Refresh.cpp
// FUNCTION: 0x0045EB20
void Renderer::FBIBindBackBuffer::Refresh()
{
    if (field_0x10 != 0)
    {
        float sy = FrameBufferEffects::s_viewportScaleY;
        unsigned int h = g_mainRenderTarget->GetHeight();
        float sx = FrameBufferEffects::s_viewportScaleX;
        unsigned int w = g_mainRenderTarget->GetWidth();
        int mh = FrameBufferEffects::s_mainHeight;
        int mw = FrameBufferEffects::s_mainWidth;
        field_0x10->Set(mw, mh, (unsigned int)((float)w * sx), (unsigned int)((float)h * sy), static_cast<D3DDriver::D3DViewport *>(field_0x10)->GetY(),
                          static_cast<D3DDriver::D3DViewport *>(field_0x10)->GetMax());
    }
}

// Stub virtuals the exe shares with identical code (folded by the linker); this unit owns the vftable.
void Renderer::FrameBufferInstruction::Refresh()
{
}
