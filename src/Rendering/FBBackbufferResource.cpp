#include "VC8StringOperations.h"
#include "Renderer/FBBackbufferResource.h"

int __cdecl _wcsicmp(const wchar_t *string1, const wchar_t *string2);

int __cdecl _wtoi(const wchar_t *str);

// From
// src/Rendering/0x0045D0E0_Renderer_FBBackbufferResource_FBBackbufferResource.cpp
// FUNCTION: 0x0045D0E0
Renderer::FBBackbufferResource::FBBackbufferResource(
    const ECBase::ECString &name, int sizeClass)
    : FrameBufferResource(name, 1) {
  this->sizeClass = sizeClass;
}

// From src/Rendering/0x0045E080_Renderer_FBBackbufferResource_SetAttribute.cpp
// FUNCTION: 0x0045E080
void Renderer::FBBackbufferResource::SetAttribute(const wchar_t *name,
                                                  const wchar_t *value) {
  if (_wcsicmp(name, L"index") == 0) {
    this->sizeClass = _wtoi(value);
    this->dirty = 1;
  }
}
