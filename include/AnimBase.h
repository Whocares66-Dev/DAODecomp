#pragma once
#include <stddef.h>
#include "RootMotion.h"
#include "Math/Vector4f.h"

class AnimModelLods;
class AnimTbi;
class SoundEventInstance;
class SoundEmitter;
namespace Graphics { class ISceneInstance; }
template<class K, class V> class Map;
namespace ECBase { class ECString; }

class AnimBase {
public:
    class ClipEventsEntry;
    class TreeClipCache;
    AnimBase();
    static AnimBase* Create(int type);
    void SetBlendTreePriority(void* treeName, int position);
    bool SetWeightById(unsigned int animId, float weight, float blendTime, void* extra);
    ClipEventsEntry* FindNodeByAnimationId(unsigned int animId);
    int GetNodeLengthById(unsigned int animId);
    static bool __stdcall CacheClipEvents(Map<int, ClipEventsEntry*>* cache, const ECBase::ECString& clip, unsigned int hash);
    void* GetNodeById(unsigned int animId);
    void* GetOrientation(void* outQuat);
    void* GetPosition(void* outPosition);

    virtual ~AnimBase();
    virtual void AddToScene(void* scene);
    virtual void RemoveFromScene();
    virtual bool SetHeraldryMap(unsigned char index, void* texture);
    virtual bool SetTintMask(void* meshName, void* texture);
    virtual bool ApplyMaterialOverrides(void* overrides);
    virtual bool AddModelByName(void* name, int flag);
    virtual void Unload();
    virtual void SetOpacity(float a, bool b);
    virtual void SetTintColor(Vector3* color, bool skipCompare);
    virtual void SetColorAlpha(float a);
    virtual void SetColor(void* vec4);
    virtual void ForwardModel134(int arg);
    virtual unsigned int GetModelStateBits();
    virtual bool SetFlaggedMeshValue(int v);
    virtual void ForwardModel37(unsigned int arg);
    virtual void UpdateModelLoads();
    virtual char LodLevelFromBand(int level, int band);
    virtual void ReleaseModelLod(int lod);
    virtual void SetModelFlags(unsigned int bits);
    virtual void ClearModelFlags(unsigned int bits);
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
    virtual void RequestModelLod(int lod, bool keep, bool async);
    virtual bool ResetGore();
    virtual bool SetTintMaskColors(void* node, void* tintBlock);

    // Allocation: 0x00A617B0 pushes 0x230 before calling operator new.
    // Constructor 0x00A60B50 and structs.csv prove the following offsets. RootMotion's Math::Vector4f members make
    // the class 16-aligned, so its own vfptr is padded to 0x10.
    unsigned char flags;                        // +0x10; constructor sets 1
    char pad_11[3];
    Graphics::ISceneInstance* sceneInstance;     // +0x14
    AnimModelLods* modelLods;                   // +0x18
    char pad_1C[0x80 - 0x1C];
    RootMotion rootMotion;                      // +0x80 (0x00A60BD8 lea ecx,[esi+0x80]; RootMotion::RootMotion 0x00A65B70)
    AnimTbi* transitionMap;                     // +0xF0
    char pad_F4[0x13C - 0xF4];
    int currentAnimId;                          // +0x13C
    int nextAnimId;                             // +0x140
    int previousAnimId;                         // +0x144
    float speed;                               // +0x148
    float blend;                               // +0x14C
    int ownerLodLevel;                          // +0x150
    int currentLodLevel;                        // +0x154
    unsigned int requestedLodMask;              // +0x158
    unsigned int unavailableLevels;             // +0x15C
    char pad_160[0x1A8 - 0x160];
    bool voiceAtListener;                       // +0x1A8
    char pad_1A9[3];
    SoundEventInstance* voiceEvent;             // +0x1AC
    SoundEmitter* voiceEmitter;                 // +0x1B0
    // Embedded types remain opaque until their shared declarations are reconciled.
    char pad_1B4[0x230 - 0x1B4];
};

typedef char AnimBase_flags_at_0x10[offsetof(AnimBase, flags) == 0x10 ? 1 : -1];
typedef char AnimBase_rootMotion_at_0x80[offsetof(AnimBase, rootMotion) == 0x80 ? 1 : -1];
typedef char AnimBase_transitionMap_at_0xF0[offsetof(AnimBase, transitionMap) == 0xF0 ? 1 : -1];
typedef char AnimBase_currentAnimId_at_0x13C[offsetof(AnimBase, currentAnimId) == 0x13C ? 1 : -1];
typedef char AnimBase_size_must_be_0x230[sizeof(AnimBase) == 0x230 ? 1 : -1];
