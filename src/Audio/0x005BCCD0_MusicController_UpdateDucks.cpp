// Candidate for 0x005BCCD0 MusicController::UpdateDucks.

namespace std {
class wstring {
public:
    wchar_t buf[8]; int pad[3];
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
    wstring& operator=(const wstring& other);
};
}

namespace ECBase {
class ECString {
public:
    bool operator==(unsigned short* text);
    bool operator!=(ECString* other);
};
}

class MusicThemeWrapper {
public:
    bool GetCurrentTrackName(void* outName);
};

class SoundPlayParams;

class SoundManager {
public:
    static void* Get();
    void StopByPath(std::wstring* path);
    bool PlayOneShot(std::wstring* path, void* pos, bool loadProject, SoundPlayParams* params);
};

class MusicController {
public:
    std::wstring seenTrack;
    char pad0[0x54 - 0x1c];
    int lastMode;
    MusicThemeWrapper* theme;
    char pad1[0x84 - 0x5c];
    float optionsVolume;
    char pad2[0x93 - 0x88];
    unsigned char themePlayingSeen;

    bool IsThemePlaying();
    void UpdateDucks();
};

// FUNCTION: 0x005BCCD0
void MusicController::UpdateDucks()
{
    bool playing = IsThemePlaying();
    std::wstring track;
    if (theme != 0)
        theme->GetCurrentTrackName(&track);
    if (themePlayingSeen == playing) {
        if (!((ECBase::ECString*)this)->operator!=((ECBase::ECString*)&track))
            goto store;
    }
    if (((ECBase::ECString*)&track)->operator==((unsigned short*)L"main")) {
        if (playing) {
            if (optionsVolume > 0.0f) {
                { std::wstring name(L"audio_categories/ducking/OnExploreMusic"); ((SoundManager*)SoundManager::Get())->PlayOneShot(&name, 0, false, 0); }
                { std::wstring name(L"audio_categories/ducking/OnCombatMusic"); ((SoundManager*)SoundManager::Get())->StopByPath(&name); }
            }
            goto checkplaying;
        }
        goto both;
    }
    if (((ECBase::ECString*)&track)->operator==((unsigned short*)L"combat")) {
        if (!playing)
            goto both;
        if (!(optionsVolume > 0.0f))
            goto checkplaying;
        { std::wstring name(L"audio_categories/ducking/OnCombatMusic"); ((SoundManager*)SoundManager::Get())->PlayOneShot(&name, 0, false, 0); }
        { const std::wstring& name = std::wstring(L"audio_categories/ducking/OnExploreMusic"); ((SoundManager*)SoundManager::Get())->StopByPath((std::wstring*)&name); }
        goto checkplaying;
    }
    { const std::wstring& name = std::wstring(L"audio_categories/ducking/OnCombatMusic"); ((SoundManager*)SoundManager::Get())->StopByPath((std::wstring*)&name); }
    { std::wstring name(L"audio_categories/ducking/OnExploreMusic"); ((SoundManager*)SoundManager::Get())->StopByPath(&name); }
checkplaying:
    if (playing)
        goto store;
both:
    { const std::wstring& name = std::wstring(L"audio_categories/ducking/OnCombatMusic"); ((SoundManager*)SoundManager::Get())->StopByPath((std::wstring*)&name); }
    { const std::wstring& name = std::wstring(L"audio_categories/ducking/OnExploreMusic"); ((SoundManager*)SoundManager::Get())->StopByPath((std::wstring*)&name); }
store:
    seenTrack = track;
    themePlayingSeen = playing;
}



