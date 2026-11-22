#include <std/_Tree/const_iterator.h>
#include <Multithreading/ScopedLock.h>
#include <Multithreading/Mutex.h>

// This translation unit supplies the full AnimBase layout below.
#define DAO_ANIMBASE_DEFINED
#include <AnimWeightRequests.h>

namespace std {
    template<> basic_string<wchar_t>::~basic_string();

    typedef map<wstring, void*>::_Mybase AnimTree;
    template<> void AnimTree::const_iterator::_Inc();
    template<> AnimTree::iterator AnimTree::erase(AnimTree::iterator);
    template<> DAO_WStringMultimapTree::iterator DAO_WStringMultimapTree::erase(
        DAO_WStringMultimapTree::iterator, DAO_WStringMultimapTree::iterator);

    template<> vector<wstring>::~vector();
}

template<class T> class WStringMap : public std::map<std::wstring, T> {
public:
    std::wstring name;
    T defaultValue;
    struct Iterator {
        typename std::map<std::wstring, T>::iterator pos;
        bool valid;
        __forceinline bool Next(WStringMap* map) {
            ++pos;
            bool result;
            if (pos == map->end()) {
                result = false;
                valid = result;
            } else {
                result = valid;
            }
            return result;
        }
    };
    ~WStringMap();
};

class RootMotion {
public:
    int pad[0x70 / 4];
    ~RootMotion();
};

class SoundEventInstance {
public:
    ~SoundEventInstance();
};

class SoundEmitter {
public:
    ~SoundEmitter();
};

class AnimModelLods {
public:
    int pad0;
    class ModelInstance* currentModel;
    ~AnimModelLods();
};

namespace ECBase { class ECString; }
class Vector3;

class AnimBase {
public:
    virtual ~AnimBase();
    virtual void AddToScene(void* scene);
    virtual void RemoveFromScene();
    virtual bool SetHeraldryMap(unsigned char index, void* texture);
    virtual bool SetTintMask(void* meshName, void* texture);
    virtual bool ApplyMaterialOverrides(void* overrides);
    virtual bool AddModelByName(ECBase::ECString* name, int flag);
    virtual void Unload();
    virtual void SetOpacity(float a, bool b);
    virtual void SetTintColor(const Vector3* color, bool skipCompare);
    virtual void SetColorAlpha(float a);
    virtual void SetColor(void* vec4);
    virtual void ForwardModel134(int arg);
    virtual unsigned int GetModelStateBits();
    virtual bool SetFlaggedMeshValue(int value);
    virtual void ForwardModel37(unsigned int param_1);
    virtual void UpdateModelLoads();
    virtual bool LodLevelFromBand(int level, int band);
    virtual void ReleaseModelLod();
    virtual void SetModelFlags(unsigned int bits);
    virtual void ClearModelFlags(unsigned int bits);
    virtual bool SetWeaponTrailsEnabled(bool enabled);
    virtual bool PlayAnimationById(unsigned int animId, float speed, float startOffset, float weight, float blend, void* treeName, bool startRootMotion);
    virtual bool PlayAnimationByName(void* name, void* treeName, float speed, float startOffset, float weight, float blend);
    virtual bool StopAnimationById(int id);
    virtual bool StopAnimation(ECBase::ECString& clip, const ECBase::ECString* tree);
    virtual void StopAll();
    virtual bool ForwardClipGroup40(void* clips, float a, float b);
    virtual bool StopClipGroup(void* clips);
    virtual bool SetSpeed(void* name, float rate, void* treeName);
    virtual bool SetAnimationTime(void* clip, float t, void* tree, int flag);
    virtual void ForwardAnimatable30(int arg);
    virtual void SetModelVisibleFlag();
    virtual bool SetBlendCurve(void* name, void* curve, bool fadeIn, void* treeName);
    virtual bool SetWeight(void* name, float weight, float blend, void* treeName);
    virtual bool AddTree(void* tree, unsigned int flags);
    virtual bool AddTreeResource(unsigned long long treeRef);
    virtual bool RemoveTree(const std::wstring& tree, unsigned int flags);
    virtual bool RemoveAllTrees();
    virtual void RequestModelLod();
    virtual bool ResetGore();
    virtual bool SetTintMaskColors(void* node, void* tintBlock);

    int pad0[(0x18 - 4) / 4];
    AnimModelLods* modelLods;
    char pad1[0x38 - 0x1C];
    WStringMap<void*> treeRecords;
    std::vector<std::wstring> treeNames;
    char pad2[0x80 - 0x74];
    RootMotion rootMotion;
    class AnimTbi* transitionMap;
    Multithreading::Mutex mutex;
    std::multimap<std::wstring, void*> clipSoundHandles;
    std::wstring currentAnimName;
    char pad4[0x168 - 0x13C];
    std::vector<std::wstring> field168[4];
    bool voiceAtListener;
    char pad6[3];
    SoundEventInstance* voiceEvent;
    SoundEmitter* voiceEmitter;
    std::wstring faceAnimName;
    std::wstring previousRootTree;
    std::wstring currentRootTree;
    AnimWeightRequests weightRequests;
};

// FUNCTION: 0x00A62300
AnimBase::~AnimBase()
{
    {
        WStringMap<void*>::Iterator it;
        Multithreading::ScopedLock lock(&mutex, true);
        WStringMap<void*>* map = &treeRecords;
        if (!map->empty()) {
            it.pos = map->begin();
            bool cont = true;
            it.valid = cont;
            do {
                WStringMap<void*>::Iterator old;
                old.pos = it.pos;
                old.valid = cont;
                const std::wstring* tree;
                if (cont) {
                    cont = it.Next(map);
                    tree = &old.pos->first;
                } else {
                    tree = &treeRecords.name;
                }
                if (tree->size() > 0) {
                    AnimBase::RemoveTree(*tree, 0xf);
                } else if (old.valid) {
                    map->erase(old.pos);
                }
            } while (cont);
        }
        if (voiceEvent) {
            delete voiceEvent;
            voiceEvent = 0;
        }
        if (voiceEmitter) {
            delete voiceEmitter;
            voiceEmitter = 0;
        }
        if (modelLods) {
            delete modelLods;
            modelLods = 0;
        }
    }
}
