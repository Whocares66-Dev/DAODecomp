#pragma once
#include "ChunkPool.h"
#include "TexManager/TextureLoadTask.h"

namespace TexManager
{
class TextureLoadTaskPool : public ChunkPool<TextureLoadTask>
{
  public:
    __forceinline TextureLoadTaskPool(unsigned int initialCount) : ChunkPool<TextureLoadTask>(initialCount)
    {
    }
    TextureLoadTask *AllocateTask();
};
} // namespace TexManager
