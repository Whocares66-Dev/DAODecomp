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

extern "C" __declspec(dllimport) void __stdcall BinkPause(void* handle, int pause);

namespace Renderer {
class MoviePlayerInternal {
public:
    char pad0[8];
    int mutexData;
    char pad1[0x28 - 12];
    void* binkHandle;
    char pad2[0x44 - 0x2c];
    bool cropToFill;
    void Pause(bool pause);
};
}

// FUNCTION: 0x004684E0
void Renderer::MoviePlayerInternal::Pause(bool pause)
{
    Multithreading::ScopedLock lock(&mutexData, true);
    if (binkHandle != 0) {
        BinkPause(binkHandle, pause ? 1 : 0);
    }
}

