namespace std {
struct wstring {
    int pad[7];
    wstring();
    ~wstring();
};

template <class T>
struct vector {
    int pad[4];
    ~vector();
};

template <>
struct vector<void*> {
    int pad[4];
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

struct SoundOccHit {
    int pad[4];
};

struct PairVec {
    int pad[4];
    void FUN_005B81A0();
    ~PairVec() { FUN_005B81A0(); }
};

template <class T>
class WStringMap {
public:
    int pad[0xB];
    ~WStringMap();
};

namespace EclipsePrivate {
class CContentRenderer;
}
class SoundProjectMap;
class MusicController;

class SoundManager {
public:
    char pad0[0x74];
    std::wstring listenerReverbPreset;
    EclipsePrivate::CContentRenderer* renderer;
    SoundProjectMap* projects;
    PairVec tableProjects;
    std::vector<void*> liveInstances;
    WStringMap<void*> maxPlaybackGroups;
    std::vector<void*> emitters;
    WStringMap<void*> categoryDuckingEvents;
    MusicController* music;
    char pad1[0x130 - 0x124];
    char occlusionPad[4];
    std::vector<SoundOccHit> occlusionHits;

    ~SoundManager();
};

// FUNCTION: 0x005B8F70
SoundManager::~SoundManager()
{
}
