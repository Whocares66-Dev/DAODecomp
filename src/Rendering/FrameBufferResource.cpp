#include "VC8StringOperations.h"
#include "Renderer/FrameBufferResource.h"
#include "Renderer/FBRenderTargetResource.h"

// The first derived field is at +0x2C in the resource constructors.
typedef char
    FrameBufferResourceSize[sizeof(Renderer::FrameBufferResource) == 0x2C ? 1
                                                                          : -1];

// From
// src/Rendering/0x004557D0_Renderer_FrameBufferResource_FrameBufferResource.cpp
// FUNCTION: 0x004557D0
Renderer::FrameBufferResource::FrameBufferResource(const ECBase::ECString &n,
                                                   int k)
    : kind(k), exposeMode(2) {
  dirty = false;
  exposed = false;
  animatable = false;
  name = n;
}

// From
// src/Rendering/0x004558D0_Renderer_FrameBufferResource_FrameBufferResource.cpp
// FUNCTION: 0x004558D0 Renderer::FrameBufferResource::~FrameBufferResource

// From src/Rendering/0x00456240_Renderer_FrameBufferResource_GetClearColor.cpp
// FUNCTION: 0x00456240
Renderer::ClearColor Renderer::FrameBufferResource::GetClearColor() const {
  return static_cast<const FBRenderTargetResource *>(this)->vec60.color;
}

// From src/Rendering/0x0045F1C0_Renderer_FrameBufferResource_IsValid.cpp
// FUNCTION: 0x0045F1C0
bool Renderer::FrameBufferResource::IsValid() { return dirty; }
