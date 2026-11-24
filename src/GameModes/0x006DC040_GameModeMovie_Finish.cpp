#include "ECBase/ECString.h"

struct NameHolder {
    int pad;
    ECBase::ECString name;
    NameHolder() : name(L"audio_categories/ducking/OnMovie") {}
};

class GfxObject {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
};

class GraphicsDevice {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual void vfA0();
    virtual void vfA4();
    virtual void vfA8();
    virtual void vfAC();
    virtual void vfB0();
    virtual void vfB4();
    virtual void vfB8();
    virtual void vfBC();
    virtual int vfC0();
};

class SoundManager {
public:
    static void* Get();
    void StopByPath(ECBase::ECString* path);
};

class CClientExoApp {
public:
    void ReturnToStartMenu(int showCredits);
};

extern GraphicsDevice* g_graphics;
extern CClientExoApp* g_clientExoApp;

class GameModeMovie {
public:
    void Finish();
    char pad0[0x84];
    bool playing;
    char pad1[7];
    int unk8C;
    int unk90;
    char pad2[4];
    bool returnToStartMenu;
};

// The sound manager stops a path given as the caller's temporary.
static __forceinline void StopSoundPath(const NameHolder& path)
{
    ((SoundManager*)SoundManager::Get())->StopByPath(const_cast<ECBase::ECString*>(&path.name));
}

// FUNCTION: 0x006DC040
void GameModeMovie::Finish()
{
    if (g_graphics->vfC0()) {
        ((GfxObject*)g_graphics->vfC0())->vf18();
    }
    int begin = unk8C;
    if (begin == 0 || (unk90 - begin) / 28 == 0) {
        StopSoundPath(NameHolder());
        playing = false;
        if (returnToStartMenu != false) {
            returnToStartMenu = false;
            g_clientExoApp->ReturnToStartMenu(0);
        }
    }
}
