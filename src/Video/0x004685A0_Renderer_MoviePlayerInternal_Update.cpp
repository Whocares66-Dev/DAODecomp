#include <windows.h>

extern "C" __declspec(dllimport) void* __stdcall BinkWait(void* bink);
extern "C" __declspec(dllimport) void __stdcall BinkRegisterFrameBuffers(void* bink, void* buffers);
extern "C" __declspec(dllimport) void __stdcall BinkDoFrame(void* bink);
extern "C" __declspec(dllimport) int __stdcall BinkShouldSkip(void* bink);
extern "C" __declspec(dllimport) void __stdcall BinkNextFrame(void* bink);
extern "C" __declspec(dllimport) unsigned __stdcall BinkGetKeyFrame(void* bink, unsigned frame, unsigned flags);
extern "C" __declspec(dllimport) int __stdcall BinkGoto(void* bink, unsigned frame, unsigned flags);

#include <Multithreading/ScopedLock.h>

namespace BinkVideo {
void __cdecl LockPlaneTextures(void* frameBuffers);
void __cdecl UnlockPlaneTextures(void* frameBuffers, void* bink);
}

namespace Graphics {
void* __cdecl GetCurrentDriver();
}

struct BinkHandleData {
    int pad[2];
    unsigned w08;
    unsigned w0c;
    int w10;
    unsigned w14;
    unsigned w18;
};

namespace Renderer {
class MoviePlayerInternal {
public:
    int pad0;
    int field4;
    int mutexBuf[8];
    void* binkHandle;
    int field2C;
    int pad1[5];
    bool flag44;
    bool flag45;
    bool flag46;
    bool hidden;
    float field48;
    int field4C;
    bool Update(bool noWait);
};
}

// FUNCTION: 0x004685A0
bool Renderer::MoviePlayerInternal::Update(bool noWait)
{
    Multithreading::ScopedLock lock(&mutexBuf, true);
    field4 = (int)Graphics::GetCurrentDriver();
    BinkHandleData* bink = (BinkHandleData*)binkHandle;
    if (bink == 0 || field2C == 0) {
        return false;
    }
    if (hidden == true) {
        return true;
    }
    unsigned local20 = 0;
    if (!noWait) {
        if (field48 != 0.0f && field4C != -1) {
            unsigned local1c = (unsigned)(bink->w14 * field48 / bink->w18 + 0.5);
            if (local1c > (unsigned)(field4C + bink->w0c)) {
                local20 = local1c - bink->w0c;
            }
        }
        if (BinkWait(bink) != 0) {
            return true;
        }
    }
    BinkVideo::LockPlaneTextures((void*)field2C);
    BinkRegisterFrameBuffers(binkHandle, (void*)(field2C + 0x20));
    void (__stdcall *doFrame)(void*) = BinkDoFrame;
    int (__stdcall *shouldSkip)(void*) = BinkShouldSkip;
    void (__stdcall *nextFrame)(void*) = BinkNextFrame;
    doFrame(binkHandle);
    while (shouldSkip(binkHandle) != 0) {
        nextFrame(binkHandle);
        doFrame(binkHandle);
    }
    BinkVideo::UnlockPlaneTextures((void*)field2C, binkHandle);
    bink = (BinkHandleData*)binkHandle;
    if (bink->w0c == bink->w08) {
        if (flag46 == false) {
            flag45 = false;
        } else {
            unsigned k = BinkGetKeyFrame(bink, 0, 2);
            BinkGoto(binkHandle, k, 0);
        }
    } else {
        if (local20 > 0) {
            unsigned u = bink->w0c + local20;
            unsigned f = BinkGetKeyFrame(bink, u, 0x81);
            if (f > u) {
                BinkGoto(binkHandle, f, 2);
            } else {
                nextFrame(binkHandle);
            }
        } else {
            nextFrame(bink);
        }
    }
    return true;
}
