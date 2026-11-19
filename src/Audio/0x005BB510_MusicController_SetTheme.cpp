namespace std {
class wstring {
public:
    int pad[7];
    wstring();
    ~wstring();
    void operator=(void* s);
};
}

namespace ECBase {
class ECString {
public:
    bool operator==(void* other);
};
}

class MusicThemeWrapper {
public:
    int unk0;
    MusicThemeWrapper();
    bool SetTheme(void* name, int delay);
};

class MusicController {
public:
    std::wstring seenTrack;
    std::wstring themeName;
    std::wstring returnTheme;
    int lastMode;
    MusicThemeWrapper* theme;
    char pad0[0x80 - 0x5C];
    float volume;
    char pad1[0x90 - 0x84];
    unsigned char initialised;
    unsigned char musicDisabled;
    unsigned char oneShotTheme;

    void StopTheme(int arg);
    void SetVolume(float volume);
    bool SetTheme(void* name, bool oneShot);
};

// FUNCTION: 0x005BB510
bool MusicController::SetTheme(void* name, bool oneShot)
{
    if (!initialised || musicDisabled || *(int*)((char*)name + 0x14) == 0) {
        StopTheme(0);
        return false;
    }
    if (theme == 0) {
        theme = new MusicThemeWrapper();
    } else {
        if (((ECBase::ECString*)name)->operator==(&themeName)) {
            return true;
        }
    }
    if (theme->SetTheme(name, 5)) {
        SetVolume(volume);
        themeName.operator=(name);
        oneShotTheme = oneShot;
        if (!oneShot) {
            returnTheme.operator=(name);
        }
    }
    lastMode = -1;
    return true;
}
