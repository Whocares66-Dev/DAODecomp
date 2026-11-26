#include "Multithreading/ScopedLock.h"
#include "GdaTables.h"
#include "AnimBase/TreeClipCache.h"

namespace Animation { class AnimationTree; }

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
    virtual bool ListTreeClips(const ECBase::ECString&, ECBase::ECDynArray<ECBase::ECString>&, ECBase::ECDynArray<ECBase::ECString>&);
};
}

namespace std {
template<> void basic_string<wchar_t, char_traits<wchar_t>, ECMemory::StringAllocator<wchar_t> >::resize(size_type);
}

struct AnimTreeRecord {
    AnimTreeRecord() : gad(0), events(0), flags(0), unkC(false), unkD(false) {}
    Map<int, AnimClip*>* gad;
    Map<int, AnimBase::ClipEventsEntry*>* events;
    unsigned flags;
    bool unkC, unkD;
};

extern WStringMap<AnimBase::TreeClipCache*> DAT_00C4C21C;

class AnimBaseCacheHelpers : public AnimBase {
public:
    bool FUN_00A60010(Map<int, AnimClip*>* cache, const ECBase::ECString& clip, unsigned int hash);
    bool FUN_00A60150(Map<int, ClipEventsEntry*>* cache, const ECBase::ECString& clip, unsigned int hash);
};

__forceinline bool HasSuffix(const ECBase::ECString& name, const wchar_t* text) {
    ECBase::ECString suffix(text);
    return name.EndsWithNoCase(suffix, 4);
}

// FUNCTION: 0x00A61B10
bool AnimBase::AddTree(const ECBase::ECString& tree, unsigned int flags) {
    bool result = true;
    if (!tree.empty()) {
        ECBase::ECString name(tree);
        if (HasSuffix(name, L".anb"))
            name.resize(name.size() - 4);
        else if (HasSuffix(name, L".cub"))
            name.resize(name.size() - 4);
        else if (HasSuffix(name, L".dlb"))
            name.resize(name.size() - 4);

        Multithreading::ScopedLock lock(&mutex, true);
        if (!treeNames.Contains(name)) {
            AnimTreeRecord* added = new AnimTreeRecord;
            treeRecords.Insert(name, added);
            treeNames.push_back(name);
        }

        AnimTreeRecord* record = static_cast<AnimTreeRecord*>(treeRecords.GetOrDefault(name));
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
            TreeClipCache* cache = DAT_00C4C21C.GetOrDefault(name);
            if (!cache) {
                cache = new TreeClipCache;
                {
                    TreeClipCache* newCache = cache;
                    ECBase::ECDynArray<ECBase::ECString> names(0);
                    {
                        ECBase::ECDynArray<ECBase::ECString> clips(0);
                        if (Animation::AnimationManager::Get()->ListTreeClips(tree, names, clips)) {
                            ECBase::ECString clip;
                            for (unsigned i = 0; i < clips.size(); ++i) {
                                clip = *static_cast<ECBase::ECString*>(clips.At(i));
                                clip.resize(clip.size() - 4);
                                unsigned hash = GdaTables::GetAnimId(
                                    static_cast<ECBase::ECString*>(names.At(i)));
                                if (loadGad)
                                    result &= static_cast<AnimBaseCacheHelpers*>(this)->FUN_00A60010(&cache->gadByRow, clip, hash);
                                if (loadEvents)
                                    result &= static_cast<AnimBaseCacheHelpers*>(this)->FUN_00A60150(&cache->eventsByRow, clip, hash);
                            }
                        }
                        DAT_00C4C21C.Insert(name, newCache);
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
