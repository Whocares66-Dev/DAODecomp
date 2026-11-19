#include <windows.h>

class Stub {
public:
    unsigned char GetByte_0xC();
};

class MusicController {
public:
    bool Initialize(unsigned int musicDisabled);
};

class SoundManager {
public:
    static void* Get();
    bool Initialize(unsigned int a, unsigned int b, unsigned int c);
    bool SyncProjects();
    unsigned int GetOutputHandle();
};

class CClientOptions {
public:
    char pad0[0x380];
    Stub field380;
    char pad1[0x3d0 - 0x381];
    Stub field3d0;
    char pad2[0x400 - 0x3d1];
    Stub field400;
    char pad3[0x6b4 - 0x401];
    Stub field6b4;
    void ApplyAudioOptions();
};

extern CClientOptions* g_ClientOptions;
extern void* g_graphics;

namespace Eclipse {
class PlatformWin32 {
public:
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vfC();
    virtual unsigned int vf10();
};
}

class EclipseGame {
public:
    char pad0[0xc8];
    Eclipse::PlatformWin32* platform;
    bool InitializeSound();
};

// FUNCTION: 0x00404260
bool EclipseGame::InitializeSound()
{
    if (!g_ClientOptions->field380.GetByte_0xC()) {
        unsigned int h = platform->vf10();
        unsigned int b;
        *(unsigned char*)&b = g_ClientOptions->field400.GetByte_0xC();
        if (((SoundManager*)SoundManager::Get())->Initialize(0, b, h)) {
            ((SoundManager*)SoundManager::Get())->SyncProjects();
            unsigned int m;
            *(unsigned char*)&m = g_ClientOptions->field3d0.GetByte_0xC();
            char* sm = (char*)SoundManager::Get();
            MusicController* mc = *(MusicController**)(sm + 0x120);
            mc->Initialize(m);
            bool noAudio = !g_ClientOptions->field6b4.GetByte_0xC();
            *(bool*)((char*)SoundManager::Get() + 0x55) = noAudio;
            g_ClientOptions->ApplyAudioOptions();
            typedef void* (__thiscall *Fn0)(void*);
            void* r = ((Fn0)((*(void***)g_graphics)[48]))(g_graphics);
            if (r != 0) {
                unsigned int h2 = ((SoundManager*)SoundManager::Get())->GetOutputHandle();
                typedef void (__thiscall *Fn1)(void*, unsigned int);
                ((Fn1)((*(void***)r)[3]))(r, h2);
            }
        }
    }
    return true;
}
