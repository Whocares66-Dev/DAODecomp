// Candidate for 0x005BD660 SoundManager::Initialize.

namespace std {
template<class T> class vector {
public:
    int pad[4];
    explicit vector(unsigned int count);
    ~vector();
    void push_back(const T& v);
};
class wstring {
public:
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    void Clear(bool release);
};
}

struct Stub {
    bool ReturnTrue();
};

namespace EclipsePrivate {
class CContentRenderer {
public:
    virtual void vf0();
    virtual bool vf1(float* vol, unsigned int a, unsigned int c);
};
void* __cdecl CreateContentRenderer_FMOD();
}

class SoundProjectMap {
public:
    char pad0[0x2c];
    SoundProjectMap();
};

class MusicController {
public:
    char pad0[0x98];
    MusicController();
    bool Initialize(bool musicDisabled);
};

class SoundManager {
public:
    char pad0[0x28];
    float stealthVolumeDb;
    char pad1[0x3d - 0x2c];
    unsigned char unk3d;
    char pad2[0x54 - 0x3e];
    unsigned char initialised;
    unsigned char occlusionEnabled;
    unsigned char unk56;
    char pad3[0x90 - 0x57];
    EclipsePrivate::CContentRenderer* renderer;
    SoundProjectMap* projects;
    char pad4[0x120 - 0x98];
    MusicController* music;

    bool Initialize(unsigned int a, unsigned int b, unsigned int c);
    void LoadSoundSettings();
    void Shutdown();
    void LoadCategoryDuckingEvents();
    void SetReverbPresets(void* names);
    static void* Get();
};

// FUNCTION: 0x005BD660
bool SoundManager::Initialize(unsigned int a, unsigned int b, unsigned int c)
{
    if (initialised != 0) {
        return true;
    }
    unk3d = (unsigned char)b;
    LoadSoundSettings();
    if (renderer == 0) {
        renderer = (EclipsePrivate::CContentRenderer*)EclipsePrivate::CreateContentRenderer_FMOD();
        if (renderer == 0) {
            goto LAB_end;
        }
    }
    if (projects == 0) {
        projects = new SoundProjectMap();
    }
    if (!renderer->vf1(&stealthVolumeDb, a, c)) {
        Shutdown();
        goto LAB_end;
    }
    unk56 = (unsigned char)a;
    if (!((Stub*)projects)->ReturnTrue()) {
        Shutdown();
        goto LAB_end;
    }
    if (music == 0) {
        music = new MusicController();
        music->Initialize(false);
    }
    initialised = 1;
LAB_end:
    LoadCategoryDuckingEvents();
    std::vector<std::wstring> v(0);
    int i = 3;
    do {
        v.push_back(std::wstring(L"force_generic"));
        i = i - 1;
    } while (i != 0);
    ((SoundManager*)Get())->SetReverbPresets(&v);
    ((ECBase::ECDynArray<std::wstring>*)&v)->Clear(false);
    i = 3;
    do {
        v.push_back(std::wstring(L""));
        i = i - 1;
    } while (i != 0);
    ((SoundManager*)Get())->SetReverbPresets(&v);
    bool result = *(bool*)&initialised;
    return result;
}
