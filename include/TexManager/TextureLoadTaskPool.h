#pragma once
#include "ChunkPool.h"
#include "TexManager/TextureLoadTask.h"

namespace TexManager
{
typedef ChunkPool<TextureLoadTask> TextureLoadTaskPool;
} // namespace TexManager
