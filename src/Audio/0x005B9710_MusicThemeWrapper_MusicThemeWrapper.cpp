#include "EclipsePrivate/CMusicThemeContent.h"  // verified class header (tools/adopt.py)
namespace EclipsePrivate {

}

class MusicThemeSource {
public:
    virtual void vslot0();
    virtual void vslot1();
    virtual void vslot2();
    virtual void vslot3();
    virtual void vslot4();
    virtual void vslot5();
    virtual void vslot6();
    virtual void vslot7();
    virtual void vslot8();
    virtual void vslot9();
    virtual void vslot10();
    virtual EclipsePrivate::CMusicThemeContent* GetContent();
};

class SoundManager {
public:
    static SoundManager* Get();
    char pad0[0x90];
    MusicThemeSource* musicTheme;
};

class MusicThemeWrapper {
public:
    EclipsePrivate::CMusicThemeContent* content;

    MusicThemeWrapper();
};

// FUNCTION: 0x005B9710
MusicThemeWrapper::MusicThemeWrapper()
{
    this->content = 0;
    if (SoundManager::Get()->musicTheme != 0)
    {
        this->content = SoundManager::Get()->musicTheme->GetContent();
    }
}
