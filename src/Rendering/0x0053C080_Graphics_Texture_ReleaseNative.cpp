namespace Multithreading {
class Mutex {
public:
    void Unlock();
};
}

namespace TexManager {
class TextureManager {
public:
    void ReleaseDeviceTexture(void* texture);
    static TextureManager* __cdecl Get();
};
}

namespace Graphics {
class Texture {
public:
    void LockMutex();
    void UnlockMutex();
    void ReleaseNative();
    int pad0[2];
    bool ownsNative;
    bool pad9[3];
    void* nativeTexture;
    int padC;
    Multithreading::Mutex mutex14;
};
}

// FUNCTION: 0x0053C080
void Graphics::Texture::ReleaseNative()
{
    LockMutex();
    if (ownsNative && nativeTexture) {
        TexManager::TextureManager* m = TexManager::TextureManager::Get();
        m->ReleaseDeviceTexture(nativeTexture);
    }
    nativeTexture = 0;
    UnlockMutex();
}
