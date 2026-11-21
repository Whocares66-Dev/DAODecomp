#include "../../include/Renderer/FrameBufferResource.h"

// From src/Rendering/0x004557D0_Renderer_FrameBufferResource_FrameBufferResource.cpp
// FUNCTION: 0x004557D0
Renderer::FrameBufferResource::FrameBufferResource(const std::wstring& n, int k) : kind(k), exposeMode(2) {
    dirty = false;
    exposed = false;
    animatable = false;
    name = n;
}

// From src/Rendering/0x004558D0_Renderer_FrameBufferResource_FrameBufferResource.cpp
// FUNCTION: 0x004558D0
Renderer::FrameBufferResource::~FrameBufferResource() {
}

// From src/Rendering/0x00456240_Renderer_FrameBufferResource_GetClearColor.cpp
// FUNCTION: 0x00456240
Renderer::ClearColor Renderer::FrameBufferResource::GetClearColor() const {
    return clearColor;
}

// From src/Rendering/0x0045F1C0_Renderer_FrameBufferResource_IsValid.cpp
// FUNCTION: 0x0045F1C0
bool Renderer::FrameBufferResource::IsValid()
{
    return unk28;
}
