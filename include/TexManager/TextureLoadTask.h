#pragma once
#include "ECBase/ECString.h"
#include "Multithreading/Task.h"
#include "Multithreading/SynchSafePointer.h"
#include "Resources.h"
#include "Graphics/Texture.h"

namespace TexManager
{
// One queued texture load (0x48 bytes): PendingLoads::QueueLoad takes it from
// the pool and queues it on the ThreadManager; Execute loads the resource and
// fills in the texture the caller holds.
class TextureLoadTask : public Multithreading::Task
{
  public:
    ECBase::ECString name;                                       // +0x18
    Multithreading::SynchSafePointer<Graphics::Texture> texture; // +0x34
    int flag;                                                    // +0x3C (the caller's load flag)
    bool done;                                                   // +0x40
    Resources res;                                               // +0x44
    TextureLoadTask();
    virtual ~TextureLoadTask();
    virtual int Execute(float unused);
};
} // namespace TexManager
