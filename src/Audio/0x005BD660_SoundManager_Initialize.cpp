// Candidate for 0x005BD660 SoundManager::Initialize.

// SoundProjectMap uses an opaque string key in its recovered map declaration.
#define wstring SoundProjectMapStringKey
#include "SoundProjectMap.h"  // verified class header (tools/adopt.py)
#undef wstring
#include "EclipsePrivate/CContentRenderer.h"  // verified class header (tools/adopt.py)

namespace std {
template<> vector<wstring>::vector(size_type);
template<> vector<wstring>::~vector();
template<> void vector<wstring>::push_back(const wstring&);
template<> basic_string<wchar_t>::basic_string(const wchar_t*);
template<> basic_string<wchar_t>::~basic_string();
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
void* __cdecl CreateContentRenderer_FMOD();
}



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
    // Init is slot 1. Its argument list is still unresolved in the base header.
    typedef bool (__thiscall *InitFn)(EclipsePrivate::CContentRenderer*, float*, unsigned, unsigned);
    if (!(*reinterpret_cast<InitFn**>(renderer))[1](renderer, &stealthVolumeDb, a, c)) {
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
