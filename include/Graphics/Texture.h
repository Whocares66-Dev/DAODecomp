#pragma once
#include "Graphics/IMemoryFootprint.h"
#include "Multithreading/Mutex.h"
#include "Multithreading/SynchSafePointerList.h"
namespace Graphics
{

class NativeTexture;
class TextureInternal;
class Texture : public Multithreading::SynchSafePointerList<Texture>, public IMemoryFootprint
{
  public:
    Texture();
    virtual ~Texture();
    virtual void GetMemoryFootprint(int *first, int *second);
    virtual void CollectResourceFootprint(int arg);
    int GetType();
    void BindToStage(int stage, void *driver);
    void LockMutex();
    bool Lock(void *a, void *b, void *c, void *d);
    bool Unlock();
    void UnlockMutex();
    void ReleaseNative();
    TextureInternal *GetNativeTexture();         // 0x0053CC40 (folded getter)
    void SetNativeTexture(TextureInternal *tex); // 0x00423ED0 (folded setter)
    void SetOverrideTexture(void *tex);          // folded setter of +0x10
    bool ownsNative;
    NativeTexture *nativeTexture;
    void *overrideTexture;
    Multithreading::Mutex mutex14;
};
} // namespace Graphics
