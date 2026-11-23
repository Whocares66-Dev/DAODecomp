#include <windows.h>
#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
#include "Math/VectorUA4f.h"  // verified class header (tools/adopt.py)

class AnimBase;
class LodOwner;
class AnimModelLods;
class AnimTbi;
class SoundEventInstance;

namespace std {
template<class T> class vector {
public:
    explicit vector(unsigned int count);
    vector();
    ~vector();
    int pad[4];
};
class wstring {
public:
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
    int pad[7];
};
template<class T> class _Tree {
public:
    void* _Buynode();
};
template<class K, class V> class multimap : public _Tree<int> {
public:
    multimap() {
        head = _Buynode();
        ((unsigned char*)head)[0x2d] = 1;
        ((void**)head)[1] = head;
        ((void**)head)[0] = head;
        ((void**)head)[2] = head;
        size = 0;
    }
    ~multimap();
    int unk0;
    void* head;
    unsigned int size;
};
}

class Vector3 {
public:
    float x, y, z;
    Vector3() {}
    Vector3(const Vector3& v) : x(v.x), y(v.y), z(v.z) {}
    static void* Zero();
};

namespace Math {

}

template<class T> class WStringMap {
public:
    WStringMap(void* defaultValue);
    ~WStringMap();
    int pad[0x2C / 4];
};

// Keep the constructor's scalar-copy Vector3 separate from the root-motion helpers.
#define Vector3 RootMotionVector3
#include "RootMotion.h"
#undef Vector3

namespace Multithreading {

}

class AnimBase;

class AnimWeightRequests {
public:
    AnimWeightRequests(AnimBase* owner, unsigned int animId);
    ~AnimWeightRequests();
    char pad[0x28];
};

class AnimModelLods {
public:
    AnimModelLods(LodOwner* o);
    char pad[0xC8];
};

void* operator_new(unsigned int size);

class AnimBase {
public:
    virtual ~AnimBase();
    virtual void AddToScene(void* scene);
    virtual void RemoveFromScene();
    virtual bool SetHeraldryMap(unsigned char index, void* texture);
    virtual bool SetTintMask(void* meshName, void* texture);
    virtual bool ApplyMaterialOverrides(void* overrides);
    virtual bool AddModelByName(void* name, int flag);
    virtual void Unload();
    virtual void SetOpacity(float a, int b);
    virtual void SetTintColor(Vector3* color, bool skipCompare);
    virtual void SetColorAlpha(float a);
    virtual void SetColor(void* vec4);
    virtual void ForwardModel134(int arg);
    virtual unsigned int GetModelStateBits();
    virtual void SetFlaggedMeshValue();
    virtual void ForwardModel37(unsigned int param_1);
    virtual void UpdateModelLoads();
    virtual void LodLevelFromBand();
    virtual void ReleaseModelLod();
    virtual void SetModelFlags();
    virtual void ClearModelFlags();
    virtual bool SetWeaponTrailsEnabled(bool enabled);
    virtual bool PlayAnimationById(unsigned int animId, float speed, float startOffset, float weight, float blend, void* treeName, bool startRootMotion);
    virtual bool PlayAnimationByName(void* name, void* treeName, float speed, float startOffset, float weight, float blend);
    virtual bool StopAnimationById(int id);
    virtual bool StopAnimation(void* clip, void* tree);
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
    virtual bool RemoveTree(void* tree, unsigned int flags);
    virtual bool RemoveAllTrees();
    virtual void RequestModelLod();
    virtual void ResetGore();
    virtual bool SetTintMaskColors(void* node, void* tintBlock);

    AnimBase();

    char pad0[0x0C];
    unsigned char flags;
    void* sceneInstance;
    AnimModelLods* modelLods;
    Vector3 tintColor;
    Math::VectorUA4f color;
    WStringMap<void*> treeRecords;
    std::vector<std::wstring> treeNames;
    char pad1[0x0C];
    RootMotion rootMotion;
    AnimTbi* transitionMap;
    Multithreading::Mutex mutex;
    std::multimap<std::wstring, void*> clipSoundHandles;
    std::wstring currentAnimName;
    int currentAnimId;
    int nextAnimId;
    int previousAnimId;
    float speed;
    float blend;
    int ownerLodLevel;
    int currentLodLevel;
    unsigned int requestedLodMask;
    unsigned int unavailableLevels;
    void* modelActivatedCallback;
    void* modelActivatedCallbackArg;
    std::vector<std::wstring> field168[4];
    bool voiceAtListener;
    SoundEventInstance* voiceEvent;
    void* voiceEmitter;
    std::wstring faceAnimName;
    std::wstring previousRootTree;
    std::wstring currentRootTree;
    AnimWeightRequests weightRequests;
};

// FUNCTION: 0x00A60B50
AnimBase::AnimBase()
    : flags(1), sceneInstance(0), modelLods(0), tintColor(*(Vector3*)Vector3::Zero()),
      color(0.0f, 1.0f, 0.0f, 0.0f), treeRecords(0), treeNames(0), rootMotion(),
      transitionMap(0), mutex(true, 0), clipSoundHandles(), currentAnimName(),
      speed(0.0f), blend(0.0f), currentAnimId(0), nextAnimId(1), previousAnimId(0),
      ownerLodLevel(-1), requestedLodMask(0), unavailableLevels(0),
      modelActivatedCallback(0), modelActivatedCallbackArg(0),
      voiceAtListener(false), voiceEvent(0), voiceEmitter(0),
      faceAnimName(), previousRootTree(), currentRootTree(), weightRequests(this, 99)
{
    modelLods = new AnimModelLods((LodOwner*)this);
}



