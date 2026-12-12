#pragma once
#include "TexManager/TextureManager.h"
#include "TexManager/DDS.h"

namespace TexManager
{
void SetThreadLoadingName(unsigned threadId,
                          const ECBase::ECString &name); // 0x00844ED0
void EnableAsyncLoading();                               // 0x00844F30
void PreloadTexture(TextureManager::TexturePtr *resource, const void *data,
                    unsigned size);                                                  // 0x00847770
void EnableTexturePool();                                                            // 0x008478F0
Graphics::Texture2D *CreateTextureFromTGA(const void *, Graphics::GraphicsDriver *); // 0x0084C590
} // namespace TexManager
