#include "ECBase/ECString.h"
#include "SoundManager.h"

class MusicController {
public:
    void EndCreditsMusic();
};

namespace GUI {
class GUIScene {
public:
    char pad0[0xc0];
    void Close();
};

class GUICredits : public GUIScene {
public:
    void Close();
};
}

// Slot 0x54 of the text widget at +0xC0 takes the caller's string.
static __forceinline void SetWidgetText(void* obj, const ECBase::ECString& text)
{
    typedef void (__thiscall *Fn)(void*, const ECBase::ECString*);
    ((Fn)((void**)*(void**)obj)[0x54 / 4])(obj, &text);
}

// FUNCTION: 0x0071F620
void GUI::GUICredits::Close()
{
    MusicController* mc = SoundManager::Get()->music;
    if (mc != 0) {
        SoundManager::Get()->music->EndCreditsMusic();
    }
    GUIScene::Close();
    SetWidgetText((char*)this + 0xc0, L"");
}
