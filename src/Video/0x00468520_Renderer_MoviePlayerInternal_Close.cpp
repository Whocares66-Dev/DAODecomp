#include <windows.h>

extern "C" __declspec(dllimport) void __stdcall BinkClose(void* handle);

namespace Multithreading {
class ScopedLock {
public:
    int unk0;
    int unk4;
    ScopedLock(void* mutex, bool lockNow);
    ~ScopedLock();
};
}

namespace Renderer {
class MoviePlayerInternal {
public:
    char pad0[8];
    int mutexData;
    char pad1[0x28 - 12];
    void* binkHandle;
    char pad2[0x45 - 0x2C];
    bool flag45;
    bool flag46;
    void DestroyFrameBuffers();
    void Close();
};
}

// FUNCTION: 0x00468520
void Renderer::MoviePlayerInternal::Close()
{
    Multithreading::ScopedLock lock(&mutexData, true);
    if (binkHandle != 0) {
        BinkClose(binkHandle);
        binkHandle = 0;
        DestroyFrameBuffers();
        flag46 = false;
        flag45 = false;
    }
}
