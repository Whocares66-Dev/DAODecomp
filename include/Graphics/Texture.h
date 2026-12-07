#pragma once
#include "Graphics/IMemoryFootprint.h"
#include "Multithreading/Mutex.h"
#include "Multithreading/SynchSafePointerList.h"
namespace ECFileAccess { class ImageTextInfo; }
namespace Graphics { class GraphicsDriver; }
namespace Graphics
{

class NativeTexture;
class MemoryFootprintTally;
class TextureInternal;
class Texture : public Multithreading::SynchSafePointerList<Texture>, public IMemoryFootprint
{
  public:
    Texture();
    virtual ~Texture();
    virtual void GetMemoryFootprint(int *first, int *second);
    virtual void CollectResourceFootprint(MemoryFootprintTally *tally);
    int GetType();
    void BindToStage(int stage, Graphics::GraphicsDriver *driver);
    void LockMutex();
    bool Lock(int *a, int *b, int *c, void *d);
    bool Unlock();
    void UnlockMutex();
    void ReleaseNative();
    TextureInternal *GetNativeTexture();         // 0x0053CC40 (folded getter)
    void SetNativeTexture(TextureInternal *tex); // 0x00423ED0 (folded setter)
    void SetOverrideTexture(TextureInternal *tex);          // folded setter of +0x10
    bool ownsNative;
    NativeTexture *nativeTexture;
    TextureInternal *overrideTexture;
    Multithreading::Mutex mutex14;
};
} // namespace Graphics
