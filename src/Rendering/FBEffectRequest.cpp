#include "Renderer/FBEffectRequest.h"

// From src/Rendering/0x00455C70_Renderer_FBEffectRequest_FBEffectRequest.cpp
// FUNCTION: 0x00455C70
Renderer::FBEffectRequest::FBEffectRequest(int owner,
                                           const ECBase::ECString &file,
                                           const ECBase::ECString &effect) {
  this->owner = owner;
  this->file = file;
  this->effect = effect;
}
