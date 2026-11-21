#include <windows.h>

namespace std {
struct wstring {
    int pad[7];
    wstring();
    ~wstring();
};
template<class K, class V> class map {
public:
    void* find(void* outResult, void* key);
};
}

template<class V> class WStringMap {
public:
    void* GetFoundValue(void* findResult);
};

namespace FMOD {
class Event {
public:
    static int __stdcall getVolume(Event* e, float* v);
    static int __stdcall setVolume(Event* e, float v);
    static int __stdcall getPitch(Event* e, float* p, int units);
    static int __stdcall setPitch(Event* e, float p, int units);
};
}

struct FindResult {
    int a;
    int b;
    bool found;
};

struct FindNode {
    char pad[0x20];
    float unk20;
    float unk24;
    float unk28;
};

extern int g_fmodEventSystem;
extern std::map<std::wstring, int> g_audioCategoryTable;

namespace EclipsePrivate {
class CContent_FMOD {
public:
    bool HasEvent(bool anyState);
    bool ApplyVolumeAndPitch();
    int pad0[0x23];
    std::wstring unk8C;
    FMOD::Event* unkA8;
    int pad1[9];
    float unkD0;
    float unkD4;
    float unkD8;
};
}

// FUNCTION: 0x005C3D10
bool EclipsePrivate::CContent_FMOD::ApplyVolumeAndPitch()
{
    if (g_fmodEventSystem == 0)
        return false;
    if (!HasEvent(false))
        return false;
    float d;
    float a;
    float volume;
    float c;
    float pitch;
    FindResult r;
    volume = 1.0f;
    FMOD::Event::getVolume(unkA8, &volume);
    a = 1.0f;
    c = 0.0f;
    d = 1.0f;
    g_audioCategoryTable.find(&r, &unk8C);
    if (r.found) {
        FindNode* n = *(FindNode**)((WStringMap<int>*)&g_audioCategoryTable)->GetFoundValue(&r);
        a = n->unk20;
        d = n->unk24;
        c = n->unk28;
    }
    if (volume != d * a * unkD4) {
        a = d * a * unkD4;
        FMOD::Event::setVolume(unkA8, a);
    }
    pitch = 0.0f;
    int res = FMOD::Event::getPitch(unkA8, &pitch, 0);
    if (pitch != unkD0 + c + unkD8) {
        float newPitch = unkD0 + c + unkD8;
        res = FMOD::Event::setPitch(unkA8, newPitch, 0);
    }
    return res == 0;
}

