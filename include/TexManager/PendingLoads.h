#pragma once
#include "ECBase/ECString.h"
#include "StringMap.h"
#include "Multithreading/SynchSafePointer.h"
#include "Resources.h"
#include "Graphics/Texture.h"
#include "TexManager/TextureLoadTask.h"
#include "TexManager/TextureLoadTaskPool.h"

namespace TexManager
{
// The textures being loaded in the background (0x8C bytes, TextureManager +0xA4
// points at it): the queued tasks by lowered texture name (a StringMap, the
// hash_map and its name and default at +0x48), then the pool they come from.
// Constructor 0x0084AA60 (StringMap(0), pool(0x400)), destructor 0x0084AAC0.
class PendingLoads : public StringMap<TextureLoadTask *, ECBase::ECString>
{
  public:
    PendingLoads();
    ~PendingLoads();
    void WaitAndClear(); // 0x0084ABB0
    // 0x0084ACC0: a texture handle whose Texture is filled in by a
    // TextureLoadTask queued on the thread manager
    Multithreading::SynchSafePointer<Graphics::Texture> QueueLoad(ECBase::ECString *name, int flag,
                                                                  const Resources &resource);
    ChunkPool<TextureLoadTask> pool; // +0x48
};
} // namespace TexManager
