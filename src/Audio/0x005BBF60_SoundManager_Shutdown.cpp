#include <windows.h>
#include "SoundProjectMap.h"  // verified class header (tools/adopt.py)
#include "EclipsePrivate/CContentRenderer.h"  // verified class header (tools/adopt.py)

class MusicController {
public:
    ~MusicController();
};

namespace EclipsePrivate {

}

class SoundManager {
public:
    char pad0[0x54];
    unsigned char initialised;
    char pad1[0x90 - 0x55];
    EclipsePrivate::CContentRenderer* renderer;
    SoundProjectMap* projects;
    char pad2[0x120 - 0x98];
    MusicController* music;

    void StopAllEmitters();
    ~SoundManager();
    void Shutdown();
    static SoundManager* s_instance;
};

// FUNCTION: 0x005BBF60
void SoundManager::Shutdown()
{
    StopAllEmitters();
    if (music) {
        delete music;
        music = 0;
    }
    if (projects) {
        delete projects;
        projects = 0;
    }
    if (renderer) {
        delete renderer;
        renderer = 0;
    }
    initialised = 0;
    if (s_instance) {
        delete s_instance;
        s_instance = 0;
    }
}
