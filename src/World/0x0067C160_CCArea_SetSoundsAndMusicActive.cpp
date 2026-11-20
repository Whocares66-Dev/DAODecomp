namespace std { class wstring { int unk0[7]; }; }

namespace ECBase {
template<class T> class ECDynArray {
public:
    static T s_default;
    T* first;
    T* last;
    __forceinline unsigned int size() const { return first ? (unsigned int)(last - first) : 0; }
    __forceinline T& operator[](unsigned int i) {
        if (first && i < (unsigned int)(last - first))
            return first[i];
        return s_default;
    }
};
template<class T> T ECDynArray<T>::s_default;
}

class CCSoundObject {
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
    virtual void vfC0();
    virtual void vfC4();
    virtual void vfC8();
    virtual void vfCC();
    virtual void vfD0();
    virtual void vfD4();
    virtual void vfD8();
    virtual void vfDC();
    virtual void vfE0();
    virtual void vfE4();
    virtual void vfE8();
    virtual void vfEC();
    virtual void vfF0();
    virtual void vfF4();
    virtual void vfF8();
    virtual void vfFC();
    virtual void vf100();
    virtual void vf104();
    virtual void vf108();
    virtual void vf10C();
    virtual void vf110();
    virtual void vf114();
    virtual void vf118();
    virtual void vf11C();
    virtual void vf120();
    virtual void vf124();
    virtual void vf128();
    virtual void vf12C();
    virtual void vf130();
    virtual void vf134();
    virtual void vf138();
    virtual void vf13C();
    virtual void SetActive(bool active);
};

class MusicController;

class SoundManager {
public:
    int pad0[0x120 / 4];
    MusicController* musicController;
    static SoundManager* Get();
};

class CClientExoApp {
public:
    CCSoundObject* GetSoundObjectById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class MusicController {
public:
    bool SetIntensity(float state, float delay);
    bool SetTheme(void* name, bool oneShot);
};

class CCArea {
public:
    int pad0[0x440 / 4];
    std::wstring musicPreset;
    int pad45C[(0x694 - 0x45C) / 4];
    ECBase::ECDynArray<unsigned int> objectIds;
    void SetSoundsAndMusicActive(bool active);
};

// FUNCTION: 0x0067C160
void CCArea::SetSoundsAndMusicActive(bool active)
{
    unsigned int count = objectIds.first == 0 ? 0 : (unsigned int)(objectIds.last - objectIds.first);
    unsigned int i;
    for (i = 0; i < count; ++i) {
        unsigned int* p;
        if (i < objectIds.size())
            p = (unsigned int*)((unsigned int)objectIds.first + i * sizeof(unsigned int));
        else
            p = &ECBase::ECDynArray<unsigned int>::s_default;
        CCSoundObject* snd = g_clientExoApp->GetSoundObjectById(*p);
        if (snd != 0)
            snd->SetActive(active);
    }
    SoundManager* sm = SoundManager::Get();
    if (sm->musicController != 0) {
        sm = SoundManager::Get();
        MusicController* mc = sm->musicController;
        if (active) {
            mc->SetTheme(&musicPreset, false);
            return;
        }
        mc->SetIntensity(0.0f, 0.0f);
    }
}
