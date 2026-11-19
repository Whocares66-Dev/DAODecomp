#include <windows.h>

namespace Multithreading {
class ScopedLock {
public:
    int unk0;
    int unk4;
    ScopedLock(void* mutex, bool lockNow);
    ~ScopedLock();
};
}

namespace BinkVideo {
void DestroyPlaneTextures(void* driver, void* handle);
}

void* __cdecl GetSubmitDriver();

namespace Renderer {
class MoviePlayerInternal {
public:
    char pad0[4];
    int field4;
    int mutexData;
    char pad1[0x2c - 12];
    void* frameBuffers;
    void DestroyFrameBuffers();
};
}

// FUNCTION: 0x004683C0
void Renderer::MoviePlayerInternal::DestroyFrameBuffers()
{
    Multithreading::ScopedLock lock(&mutexData, true);
    if (field4 != 0) {
        void* h = frameBuffers;
        if (h != 0) {
            BinkVideo::DestroyPlaneTextures(GetSubmitDriver(), h);
            delete (char*)frameBuffers;
            frameBuffers = 0;
        }
    }
}
