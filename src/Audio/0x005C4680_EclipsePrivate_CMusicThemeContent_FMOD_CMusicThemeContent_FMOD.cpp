namespace std {
struct wstring {
    int pad[7];
    wstring();
    ~wstring();
};
}

namespace std {
template<class T> struct vector {
    int pad[4];
    vector(unsigned int count);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

namespace EclipsePrivate {
class CMusicThemeContent {
public:
    virtual ~CMusicThemeContent();
};
class CMusicThemeContent_FMOD : public CMusicThemeContent {
public:
    CMusicThemeContent_FMOD();
    virtual void SetTheme();
    virtual void SetTrack();
    virtual void Update();
    virtual void Restart();
    virtual void SetPaused(int paused);
    virtual void SetVolume();
    virtual void SetMusicState();
    virtual void GetReturnToMainOnEnd();
    virtual void Stop(int unused);
    virtual void IsPlaying();
    virtual void HasTrackEnded();
    virtual void GetDebugText();
    virtual bool GetCurrentTrackName(std::wstring* out);
    std::wstring unk04;
    int unk20;
    int unk24;
    int unk28;
    int unk2C;
    int unk30;
    int unk34;
    int unk38;
    int unk3C;
    int unk40;
    int unk44;
    int unk48;
    std::wstring unk4C;
    std::wstring unk68;
    std::wstring unk84;
    std::wstring unkA0;
    std::wstring unkBC;
    std::wstring unkD8;
    std::wstring unkF4;
    float unk110;
    float unk114;
    float unk118;
    float unk11C;
    int unk120;
    float unk124;
    int unk128;
    char pad12C[0x138 - 0x12C];
    float unk138;
    int unk13C;
    int unk140;
    int unk144;
    int unk148;
    std::vector<int> unk14C;
    unsigned char unk15C;
    unsigned char unk15D;
};
}

// FUNCTION: 0x005C4680
EclipsePrivate::CMusicThemeContent_FMOD::CMusicThemeContent_FMOD() : unk14C(0)
{
    unk124 = 0.0f;
    unk44 = 0;
    unk2C = 0;
    unk110 = 1.0f;
    unk30 = 0;
    unk114 = 1.0f;
    unk48 = 0;
    unk34 = 0;
    unk118 = 0.0f;
    unk38 = 0;
    unk11C = 0.0f;
    unk24 = 0;
    unk28 = 0;
    unk128 = 0;
    unk120 = 0;
    unk138 = 1.0f;
    unk13C = 0;
    unk140 = 0;
    unk144 = 0;
    unk15C = 0;
    unk15D = 0;
    unk3C = 0;
    unk40 = 0;
    unk20 = 0;
    unk148 = 0;
}
