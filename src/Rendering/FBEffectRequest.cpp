#include "../../include/Renderer/FBEffectRequest.h"

// From src/Rendering/0x00455C70_Renderer_FBEffectRequest_FBEffectRequest.cpp
// FUNCTION: 0x00455C70
Renderer::FBEffectRequest::FBEffectRequest(int owner, const std::wstring& file, const std::wstring& effect)
{
    this->owner = owner;
    this->file = file;
    this->effect = effect;
}
