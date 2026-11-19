struct NameBuf;

namespace std {
struct wstring {
    int pad[7];
    wstring();
    ~wstring();
    NameBuf FUN_004C3AE0();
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
    virtual ~CMusicThemeContent() {}
};
class CMusicThemeContent_FMOD : public CMusicThemeContent {
public:
    CMusicThemeContent_FMOD();
    virtual ~CMusicThemeContent_FMOD();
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
    std::vector<void*> unk14C;
    unsigned char unk15C;
    unsigned char unk15D;
};
}

void __cdecl operator_delete(void* p) throw();

struct NameBuf {
    int unk0;
    union {
        wchar_t buf[8];
        wchar_t* ptr;
    } u;
    unsigned int size;
    unsigned int cap;
    ~NameBuf() {
        if (cap >= 0x10)
            operator_delete(u.ptr);
    }
};

extern int* g_fmodEventSystem;

// FUNCTION: 0x005C38F0
EclipsePrivate::CMusicThemeContent_FMOD::~CMusicThemeContent_FMOD()
{
    Stop(1);
    unk24 = 0;
    int* sys = g_fmodEventSystem;
    if (sys != 0) {
        NameBuf name = unk4C.FUN_004C3AE0();
        wchar_t* p = name.cap >= 0x10 ? name.u.ptr : name.u.buf;
        int* ev;
        int r = ((int (__stdcall*)(int*, wchar_t*, int**))((*(int**)sys)[11]))(sys, p, &ev);
        if (r == 0)
            ((void (__stdcall*)(int*))(*(int**)ev)[0])(ev);
    }
}
