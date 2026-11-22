#include "SoundPlayParams.h"  // verified class header (tools/adopt.py)
#define wstring VC8WString
#include <xtree>
#undef wstring
void __cdecl _invalid_parameter_noinfo();
namespace std {
template<> class basic_string<wchar_t, char_traits<wchar_t>, allocator<wchar_t> > {
public:
    int allocator;
    wchar_t buffer[8];
    int length;
    int capacity;
    basic_string(const wchar_t*);
    ~basic_string();
};

template <class T>
struct vector {
    int pad;
    T* first;
    T* last;
    T* end;
    static T s_default;
    __forceinline unsigned size() const { return first == 0 ? 0 : (unsigned)(last-first); }
    __forceinline T& ElementAt(unsigned n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return *(first + n);
    }
    __forceinline T* GetOrDefault(unsigned n) {
        if (first != 0) {
            if (n < size()) return &ElementAt(n);
        }
        return &s_default;
    }
};
}


void __cdecl _invalid_parameter_noinfo();

struct SoundName {
    char pad0[0x14];
    int length;
};

struct DuckEntry;

struct DuckNode {
    DuckNode* left;
    DuckNode* parent;
    DuckNode* right;
    char key[0x1c];
    DuckEntry* value;
};

class SoundEventInstance {
public:
    unsigned char UpdateDucks(float dt);
    bool Stop(unsigned char immediate);
    bool Start(int startArg, bool cutsceneScale);
};

struct DuckEntry {
    SoundEventInstance* inst;
    int count;
};

class MusicController {
public:
    void UpdateDucks();
};

namespace std {
template<class Key, class Value, class Compare, class Alloc, bool Multi>
struct _Tmap_traits : _Container_base {
    typedef Key key_type;
    typedef pair<const Key, Value> value_type;
    typedef Compare key_compare;
    typedef Alloc allocator_type;
    typedef value_type* _ITptr;
    typedef value_type& _IReft;
    class value_compare;
    enum { _Multi = Multi };
    Compare comp;
};
template<class Key, class Value, class Compare = less<Key>,
         class Alloc = allocator<pair<const Key, Value> > >
class map : public _Tree<_Tmap_traits<Key, Value, Compare, Alloc, false> > {};
}
typedef std::map<std::VC8WString, void*> DuckMap;
struct DuckIter {
    DuckMap::const_iterator pos;
    bool valid;
};
template<class T> class WStringMap {
public:
    DuckMap map;
    int pad[7];
    T defaultValue;
    __forceinline bool Begin(DuckIter* it) {
        if (map.empty()) return false;
        it->pos = map.begin();
        it->valid = true;
        return true;
    }
    __forceinline const T& GetFoundValue(DuckIter* it) {
        return it->valid ? it->pos->second : defaultValue;
    }
    __forceinline bool Next(DuckIter* it) {
        if (!it->valid) return false;
        ++it->pos;
        if (it->pos == map.end()) return false;
        return it->valid;
    }
};

class SoundManager {
public:
    char pad0[0x5c];
    int gameMode;
    int previousGameMode;
    char pad1[0xa8 - 0x64];
    std::vector<SoundEventInstance*> liveInstances;
    char pad2[0xf4 - 0xb8];
    WStringMap<void*> categoryDuckingEvents;
    MusicController* music;

    bool PlayOneShot(const std::VC8WString& path, void* pos, bool loadProject, SoundPlayParams* params);
    bool SetCategory(void* name, float* gain, float* volume, float* pitch);
    void StopByPath(const std::VC8WString& path);
    void UpdateDucking(float dt);
};

// FUNCTION: 0x005BD220
void SoundManager::UpdateDucking(float dt)
{
    if (previousGameMode != gameMode) {
        switch (gameMode) {
        default: break;
        case 4:
            if (previousGameMode != 5) PlayOneShot(L"audio_categories/ducking/OnCutscene", 0, false, 0);
            break;
        case 5:
            if (previousGameMode != 4) PlayOneShot(L"audio_categories/ducking/OnCutscene", 0, false, 0);
            break;
        case 2:
            PlayOneShot(L"audio_categories/ducking/OnDeath", 0, false, 0);
            break;
        case 9:
            PlayOneShot(L"audio_categories/ducking/OnGameLoading", 0, false, 0);
            break;
        }
        switch (previousGameMode) {
        case 4:
            if (gameMode != 5) StopByPath(L"audio_categories/ducking/OnCutscene");
            break;
        case 5:
            if (gameMode != 4) StopByPath(L"audio_categories/ducking/OnCutscene");
            break;
        case 2:
            StopByPath(L"audio_categories/ducking/OnDeath");
            break;
        case 9:
            StopByPath(L"audio_categories/ducking/OnGameLoading");
            break;
        }
    }
    if (music) {
        music->UpdateDucks();
    }
    DuckIter it;
    if (categoryDuckingEvents.Begin(&it)) {
        do {
            DuckEntry* e = (DuckEntry*)categoryDuckingEvents.GetFoundValue(&it);
            if (e->count > 0) e->inst->Start(0, false);
            else e->inst->Stop(0);
        } while (categoryDuckingEvents.Next(&it));
    }
    std::VC8WString empty(L"");
    float gain = 1.0f;
    float pitch = 0.0f;
    SetCategory(&empty, &gain, 0, &pitch);
    unsigned int n = liveInstances.size();
    for (unsigned int i = 0; i < n; i++) {
        SoundEventInstance** p = liveInstances.GetOrDefault(i);
        if (*p) (*p)->UpdateDucks(dt);
    }
}


