#include <windows.h>

extern "C" __declspec(dllimport) void __stdcall BinkSetVolume(void* bink, int channel, int volume);

namespace Renderer {
class MoviePlayerInternal {
public:
    char pad0[8];
    int mutexData;
    char pad1[0x28 - 12];
    void* binkHandle;
    char pad2[0x50 - 0x2C];
    int volume;
    bool hasVolume;
    void ApplyVolume();
};
}

struct BinkHandleData {
    char pad0[0xd0];
    int count;
    char pad1[0x250 - 0xd4];
    int* channels;
};

// FUNCTION: 0x00468270
void Renderer::MoviePlayerInternal::ApplyVolume()
{
    int vol;
    if (hasVolume) {
        vol = volume;
    } else {
        vol = 0;
    }
    if (binkHandle != 0) {
        void (__stdcall *setVol)(void*, int, int) = BinkSetVolume;
        for (int i = 0; i < ((BinkHandleData*)binkHandle)->count; ++i) {
            setVol(binkHandle, ((BinkHandleData*)binkHandle)->channels[i], vol);
        }
    }
}
