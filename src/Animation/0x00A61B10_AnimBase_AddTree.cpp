#include "Multithreading/ScopedLock.h"

namespace std {
class wstring {
public:
    wstring();
    wstring(const wchar_t*);
    wstring(const wstring&);
    ~wstring();
    wstring& operator=(const wstring&);
    void resize(unsigned);

    int unk0;
    wchar_t buffer[8];
    unsigned size;
    unsigned capacity;
};

template<class T> class vector {
public:
    explicit vector(unsigned);
    ~vector();
    void push_back(const T&);

    __forceinline unsigned size() const {
        if (first == 0) return 0;
        int bytes = reinterpret_cast<const char*>(last) - reinterpret_cast<const char*>(first);
        return bytes / static_cast<int>(sizeof(T));
    }

    int unk0;
    T* first;
    T* last;
    T* end;
};

template<class K, class V> struct map;
}

namespace ECBase {
class ECString : public std::wstring {
public:
    ECString() {}
    ECString(const wchar_t* s) : std::wstring(s) {}
    ECString(const ECString& s) : std::wstring(s) {}
    ECString& operator=(const ECString& s) {
        std::wstring::operator=(s);
        return *this;
    }
    bool FUN_004C0F10(const ECString&, unsigned) const;
};
}

class StringList : public std::vector<ECBase::ECString> {
public:
    bool Contains(const ECBase::ECString&);
};

class Core {
public:
    template<class T> T* VectorAtOrEmpty(unsigned);
};

template<class T> class WStringMap {
public:
    unsigned char insert(const ECBase::ECString&, T const&);
    T& FUN_006003E0(const ECBase::ECString&);
    char pad0[0x2c];
};

class GdaTables {
public:
    static int GetAnimId(const ECBase::ECString*);
};

namespace Animation { class AnimationTree; }

namespace Multithreading {
template<class T> class SynchSafePointer {
public:
    void CopyFrom(const SynchSafePointer&);
    __forceinline SynchSafePointer(const SynchSafePointer& s) { CopyFrom(s); }
    ~SynchSafePointer() { Release(); }
    void Release();

    T* target;
    bool weak;
};
}

typedef Multithreading::SynchSafePointer<Animation::AnimationTree> TreePointer;

class Animatable {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual bool AddTree(TreePointer);
};

class Model {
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
    virtual Animatable* GetAnimatable();
};

class AnimModelLods {
public:
    int unk0;
    Model* currentModel;
};

namespace Animation {
class AnimationManager {
public:
    static AnimationManager* Get();
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual TreePointer GetTree(const ECBase::ECString&);
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual bool ListTreeClips(const ECBase::ECString&, std::vector<ECBase::ECString>&, std::vector<ECBase::ECString>&);
};
}

class AnimClip;
class AnimBase {
public:
    class ClipEventsEntry;
    class TreeClipCache;
    typedef std::map<int, AnimClip*> GadMap;
    typedef std::map<int, ClipEventsEntry*> EventMap;

    struct TreeRecord {
        TreeRecord() : gad(0), events(0), flags(0), unkC(false), unkD(false) {}
        GadMap* gad;
        EventMap* events;
        unsigned flags;
        bool unkC, unkD;
    };

    static WStringMap<TreeClipCache*> s_treesByName;
    bool CacheClipGad(GadMap*, const ECBase::ECString&, unsigned);
    bool CacheClipEvents(EventMap*, const ECBase::ECString&, unsigned);
    bool AddTree(const ECBase::ECString& tree, unsigned flags);

    char pad0[0x18];
    AnimModelLods* modelLods;
    char pad1C[0x38 - 0x1c];
    WStringMap<TreeRecord*> treeRecords;
    StringList treeNames;
    char pad74[0xf4 - 0x74];
    Multithreading::Mutex mutex;
};

#define DAO_ANIMBASE_CLASS_DECLARED
#include "AnimBase/TreeClipCache.h"

__forceinline bool HasSuffix(const ECBase::ECString& name, const wchar_t* text) {
    ECBase::ECString suffix(text);
    return name.FUN_004C0F10(suffix, 4);
}

// FUNCTION: 0x00A61B10
bool AnimBase::AddTree(const ECBase::ECString& tree, unsigned flags) {
    bool result = true;
    if (tree.size != 0) {
        ECBase::ECString name(tree);
        if (HasSuffix(name, L".anb"))
            name.resize(name.size - 4);
        else if (HasSuffix(name, L".cub"))
            name.resize(name.size - 4);
        else if (HasSuffix(name, L".dlb"))
            name.resize(name.size - 4);

        Multithreading::ScopedLock lock(&mutex, true);
        if (!treeNames.Contains(name)) {
            TreeRecord* added = new TreeRecord;
            treeRecords.insert(name, added);
            treeNames.push_back(name);
        }

        TreeRecord* record = treeRecords.FUN_006003E0(name);
        record->unkC = (flags >> 4) & 1;
        bool loadTree = (flags & 1) && !(record->flags & 1);
        bool loadGad = (flags & 12) && !(record->flags & 12);
        bool loadEvents = (flags & 2) && !(record->flags & 2);
        record->flags |= flags & 14;

        if (loadTree) {
            Model* model = modelLods->currentModel;
            if (model) {
                Animatable* anim = model->GetAnimatable();
                if (anim) {
                    TreePointer ptr = Animation::AnimationManager::Get()->GetTree(tree);
                    if (ptr.target) {
                        result = anim->AddTree(ptr) & 1;
                        record->flags |= 1;
                    }
                }
            }
        }

        if (loadGad || loadEvents) {
            TreeClipCache* cache = s_treesByName.FUN_006003E0(name);
            if (!cache) {
                cache = new TreeClipCache;
                {
                    TreeClipCache* newCache = cache;
                    std::vector<ECBase::ECString> names(0);
                    {
                        std::vector<ECBase::ECString> clips(0);
                        if (Animation::AnimationManager::Get()->ListTreeClips(tree, names, clips)) {
                            ECBase::ECString clip;
                            for (unsigned i = 0; i < clips.size(); ++i) {
                                clip = *reinterpret_cast<Core*>(&clips)->VectorAtOrEmpty<ECBase::ECString>(i);
                                clip.resize(clip.size - 4);
                                unsigned hash = GdaTables::GetAnimId(
                                    reinterpret_cast<Core*>(&names)->VectorAtOrEmpty<ECBase::ECString>(i));
                                if (loadGad)
                                    result &= CacheClipGad(&cache->gadByRow, clip, hash);
                                if (loadEvents)
                                    result &= CacheClipEvents(&cache->eventsByRow, clip, hash);
                            }
                        }
                        s_treesByName.insert(name, newCache);
                    }
                }
            }
            if (!record->gad && !record->events) {
                ++cache->refCount;
                record->gad = &cache->gadByRow;
                record->events = &cache->eventsByRow;
            }
        }
    }
    return result;
}
