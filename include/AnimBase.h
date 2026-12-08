#pragma once
namespace Animation { class AnimationTree; }
namespace FMOD { class Event; }
#include <stddef.h>
#include "RootMotion.h"
#include "Math/Vector4f.h"
#include "Math/VectorUA4f.h"
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "Multithreading/Mutex.h"
#include "WStringMap.h"
#include "AnimWeightRequests.h"
class IRoomLayout;
#include <map>
#include <vector>
#include "Multithreading/SynchSafePointer.h"
class CAppearance;
namespace Graphics { class IRenderableNode; }

class AnimModelLods;
class AnimTbi;
class TintBlock;
class SoundEventInstance;
class SoundEmitter;
namespace Graphics
{
class ISceneInstance;
class IBaseObject;
} // namespace Graphics
template <class K, class V> class Map;

class AnimBase
{
  public:
    class ClipEventsEntry;
    class TreeClipCache;
    struct TreeRecord
    {
        TreeRecord() : gadCache(0), eventsCache(0), flags(0), isOverrideTree(false), partlyRemoved(false)
        {
        }
        Map<int, AnimClip *> *gadCache;
        Map<int, ClipEventsEntry *> *eventsCache;
        unsigned int flags;
        bool isOverrideTree;
        bool partlyRemoved;
    };
    static WStringMap<TreeClipCache *> s_treesByName;        // 0x00C4C21C
    AnimBase();                                              // 0x00A60B50
    static AnimBase *Create(int type);                       // 0x00A61770
    void SetBlendTreePriority(ECBase::ECString *treeName, int position); // 0x00A60810
    void MoveTreeBefore(ECBase::ECString *treeName, ECBase::ECString *beforeName);   // 0x00A60980
    void SwapTreesIfOutOfOrder(ECBase::ECString *a,
                               ECBase::ECString *b); // 0x00A5E090
    int FindTreeIndex(const ECBase::ECString &name); // 0x00A5E150
    // blendRate: rate in weight units per second (passed to WeightTween::SetLinear), not a duration.
    bool SetWeightById(unsigned int animId, float weight, float blendRate,
                       ECBase::ECString *extra); // 0x00A5C840
    bool SetBlendCurveById(unsigned int animId, float *curve, bool fadeIn,
                           ECBase::ECString *extra);                         // 0x00A5C8A0
    bool SetAnimationTimeById(int animId, float time);           // 0x00A5C980
    ClipEventsEntry *FindNodeByAnimationId(unsigned int animId); // 0x00A5E500
    int GetNodeLengthById(unsigned int animId);                  // 0x00A5F7A0
    int GetNodeLengthByName(const ECBase::ECString *name);                         // 0x00A5EE50
    bool CacheClipEvents(Map<int, ClipEventsEntry *> *cache, const ECBase::ECString &clip,
                         unsigned int hash); // 0x00A60150
    bool CacheClipGad(Map<int, AnimClip *> *cache, const ECBase::ECString &clip,
                      unsigned int hash);       // 0x00A60010
    AnimClip *GetNodeById(unsigned int animId); // 0x00A5E390: GetNodeLengthById 0x00A5F7C3 calls
                                                // AnimClip::GetLengthMs 0x00A38ED0 on the result
    Quaternion *GetOrientation(Quaternion *outQuat);      // 0x00A5CD00
    Math::Vector4f *GetPosition(Math::Vector4f *outPosition);       // 0x00A5D9B0
    bool SetOrientation(const Quaternion *orientation);   // 0x00A5CCC0
    bool SetPosition(Math::Vector4f *position); // 0x00A5CD50
    bool SetPosition(Vector3 *position);        // 0x00A5CDF0
    bool SetFacingFromDirection(Vector3 *direction,
                                bool useElevation);                // 0x00A5CBE0
    void AddLodModelName(ECBase::ECString *name, unsigned int level);          // 0x00A60B30
    void AddModelToScene(Graphics::IBaseObject *model);                             // 0x00A5C7F0
    bool ApplyModelOpacity(Graphics::IBaseObject *model, float opacity, bool flag); // 0x00A61280
    // 0x00A5CB30 (ret 8): a member: ForwardModel37 0x00A5D870 keeps this in ecx
    // for the call (loads the lods into edx); model is
    // AnimModelLods::currentModel ([lods+4]), whose slot 37 (+0x94) it calls
    void CallModelSlot37(Graphics::IBaseObject *model, IRoomLayout *arg);
    void FadeInTreeIfSilent(ECBase::ECString *tree, float blend); // 0x00A5F250
    float *FindBlendCurve(int idA, int idB, ECBase::ECString *treeA,
                         ECBase::ECString *treeB);                           // 0x00A5F350
    ECBase::ECString *FindTreeNameForClip(const ECBase::ECString *clipName); // 0x00A5E730
    // 0x00A5CA20 (ret 8): a member: LoadModel 0x00A5CF07 and LoadModels
    // 0x00A5CFEF set ecx = this for the call; dest is their ECString local
    // (constructor 0x004C0D90, destructor 0x004C0DB0) that ECString::Format fills
    void FormatModelKey(unsigned int value, ECBase::ECString *dest);
    void ForwardAnimatable9C();                        // 0x00A5D2B0
    int GetAnimationState(unsigned int animId);        // 0x00A5E8A0
    int GetAnimationTime(ECBase::ECString *name);                  // 0x00A5F1E0
    int GetAnimationTimeById(int animId);              // 0x00A5F980
    ECBase::ECString *GetClipRootTreeName(int clipId);             // 0x00A5F440
    Graphics::ISceneInstance *GetSceneInstance();                       // 0x00A5CBA0
    float GetVoiceLength();                            // 0x00A5D4D0
    float GetWeight(ECBase::ECString *name, ECBase::ECString *treeName);       // 0x00A5EFA0
    float GetWeightById(int animId, ECBase::ECString *treeName);   // 0x00A5F810
    bool HasAnimationById(unsigned int id, ECBase::ECString *arg); // 0x00A5D920
    bool IsAnimationLoaded(ECBase::ECString *name,
                           ECBase::ECString *treeName);       // 0x00A5CB50 (library name; was HasAnimationByName)
    bool HasAnyLodSlot();                         // 0x00A5CB20
    bool HasSceneInstance();                      // 0x00A5C830
    bool HasVoice();                              // 0x00A5C9D0
    bool IsAnimationLooping(unsigned int animId); // 0x00A5E940
    bool IsLodRequested(unsigned int level);      // 0x00A5CAB0
    bool IsVoiceFinished();                       // 0x00A5D440
    bool IsVoicePlaying();                        // 0x00A5C9E0
    void KeepClipEventHandle(const ECBase::ECString &clipName,
                             FMOD::Event *handle); // 0x00A60260
    static bool LoadAppearanceModels(AnimBase *animBase, ECBase::ECDynArray<ECBase::ECString> *nameList, int mask, int unused,
                                     CAppearance *appearance); // 0x006A1180
    // 0x006A1180 as BuildAppearanceModel 0x006C0DE0 calls it: its bool argument is pushed without
    // widening (the callee's own body takes the dword)
    static bool LoadAppearanceModels(void *animBase, void *nameList, int mask, bool unused, void *appearance);
    static bool __cdecl LoadAppearanceTree(AnimBase *animBase, int row, int arg3, unsigned int columnHash,
                                           unsigned char gender, unsigned char gender2,
                                           unsigned char isOverride);                            // 0x006A1470
    bool LoadModel(ECBase::ECString *a, unsigned int name, int b, int c, Math::Vector4f *d, const Quaternion *e, int f); // 0x00A5CEB0
    bool LoadModels(ECBase::ECDynArray<ECBase::ECString> *a, unsigned int b, int name, int c, Math::Vector4f *d, const Quaternion *e, int f, Graphics::IBaseObject *g); // 0x00A5CF90
    void LoadTransitionMap(ECBase::ECString *name);                                                          // 0x00A5D5A0
    void OnModelActivated(int param);                                                            // 0x00A5D660
    void PlayCurrentAnimation(float startOffset,
                              bool startRootMotion); // 0x00A5F9C0
    bool PlayVoice(const ECBase::ECString &faceAnim, const ECBase::ECString &faceGroup,
                   const ECBase::ECString &eventName, bool faceSync, bool keepPrevious,
                   ECBase::ECString *reverbPreset);            // 0x00A5DA60
    void ReapplyCurrentAnimation();                            // 0x00A5FDA0
    void ReleaseClipAttachments(const ECBase::ECString &clip); // 0x00A603C0
    void ReleaseTransitionMap();                               // 0x00A5CA00
    void SetAnimationPaused(unsigned char paused);             // 0x00A5D820
    void SetCurrentAnimation(int animId, float speed, float blend, float startOffset, const ECBase::ECString *name, const ECBase::ECString *treeName,
                             bool startRootMotion); // 0x00A5FCC0
    void SetCurrentAnimationByName(const ECBase::ECString *name, float speed, float blend, float startOffset, const ECBase::ECString *treeName,
                                   bool startRootMotion);   // 0x00A60220
    bool SetMeshes28(Graphics::IBaseObject *model, int value);               // 0x00A61500
    void SetNextAnimationIfNotLooping(unsigned int animId); // 0x00A5F480
    void SetOwnerLodLevel(int level);                       // 0x00A5D640
    void SetRequestedLods(unsigned int mask, bool arg);     // 0x00A5CA60
    void SetRootBlendCurveById(int animId, float *curve,
                               bool fadeIn);                       // 0x00A5F300
    void SetRootWeightById(int animId, float weight, float blend); // 0x00A5F2A0
    void SetUnavailableLevels(unsigned int levels);                // 0x00A5CAE0
    void SetWeightRequest(int slot, int mode, float value,
                          float blend);                    // 0x0069F620
    void StopTreeAnimations(const ECBase::ECString &tree); // 0x00A60FC0
    bool StopVoice(bool deleteEmitter, bool cancelFade);   // 0x00A5D360
    unsigned int UnavailableLevels();                      // 0x00A5CB10

    virtual ~AnimBase();
    virtual void AddToScene(Graphics::ISceneInstance *scene);
    virtual void RemoveFromScene();
    virtual bool SetHeraldryMap(unsigned char index, ECBase::ECString *texture);
    virtual bool SetTintMask(ECBase::ECString *meshName, ECBase::ECString *texture);
    virtual bool ApplyMaterialOverrides(std::vector<TintBlock> *overrides);
    virtual bool AddModelByName(ECBase::ECString *name, TintBlock *tintBlock);
    virtual void Unload();
    virtual bool SetOpacity(float a,
                            bool b); // slot 8, 0x00A61900: returns ApplyModelOpacity's result
                                     // (call 0x00A61280; ret 8); CCObject::ApplyFade
                                     // 0x00695112 returns its al
    virtual void SetTintColor(const Vector3 *color, bool skipCompare);
    virtual void SetColorAlpha(float a);
    virtual void SetColor(float *vec4);
    virtual void ForwardModel134(bool arg);
    virtual unsigned int GetModelStateBits();
    virtual bool SetFlaggedMeshValue(int v);
    virtual void ForwardModel37(IRoomLayout *arg);
    virtual void UpdateModelLoads();
    virtual char LodLevelFromBand(int level, bool band);
    virtual void ReleaseModelLod(int lod);
    virtual void SetModelFlags(unsigned int bits);
    virtual void ClearModelFlags(unsigned int bits);
    virtual void SetWeaponTrailsEnabled(bool enabled);
    // blendRate: rate in weight units per second (passed to WeightTween::SetLinear), not a duration.
    virtual bool PlayAnimationById(unsigned int animId, float speed, float startOffset, float weight, float blendRate,
                                   ECBase::ECString *treeName, bool startRootMotion);
    virtual bool PlayAnimationByName(ECBase::ECString *name, ECBase::ECString *treeName, float speed, float startOffset, float weight,
                                     float blendRate);
    virtual bool StopAnimationById(int id);
    virtual bool StopAnimation(const ECBase::ECString &clip, const ECBase::ECString *tree);
    virtual void StopAll();
    virtual bool ForwardClipGroup40(ECBase::ECDynArray<ECBase::ECString> *clips, float a, float b);
    virtual bool StopClipGroup(ECBase::ECDynArray<ECBase::ECString> *clips);
    virtual bool SetSpeed(const ECBase::ECString *name, float rate, const ECBase::ECString *treeName);
    virtual bool SetAnimationTime(ECBase::ECString *clip, float t, ECBase::ECString *tree, int flag);
    virtual void ForwardAnimatable30(Math::Vector4f * arg);
    virtual void SetModelVisibleFlag();
    virtual bool SetBlendCurve(ECBase::ECString *name, float *curve, bool fadeIn, ECBase::ECString *treeName);
    virtual bool SetWeight(ECBase::ECString *name, float weight, float blend, ECBase::ECString *treeName);
    virtual bool AddTree(const ECBase::ECString &tree, unsigned int flags);
    virtual bool AddTreeResource(Multithreading::SynchSafePointer<Animation::AnimationTree> treeRef);
    virtual bool RemoveTree(const ECBase::ECString *tree, unsigned int flags);
    virtual bool RemoveAllTrees();
    virtual void RequestModelLod(int lod, bool keep, bool async);
    virtual bool ResetGore();
    virtual bool SetTintMaskColors(Graphics::IRenderableNode *node, TintBlock *tintBlock);

    // Allocation: 0x00A617B0 pushes 0x230 before calling operator new.
    // Constructor 0x00A60B50 and structs.csv prove the following offsets.
    // RootMotion's Math::Vector4f members make the class 16-aligned, so its own
    // vfptr is padded to 0x10.
    unsigned char flags; // +0x10; constructor sets 1
    char pad_11[3];
    Graphics::ISceneInstance *sceneInstance;        // +0x14
    AnimModelLods *modelLods;                       // +0x18
    Vector3 tintColor;                              // +0x1C: OnModelActivated 0x00A5D6FE passes its address to
                                                    // SetTintColor (slot 9); the constructor 0x00A60B50 copies
                                                    // Vector3::Zero into it
    Math::VectorUA4f color;                         // +0x28
    WStringMap<TreeRecord *> treeRecords;                 // +0x38
    ECBase::ECDynArray<ECBase::ECString> treeNames; // +0x64
    char pad_74[0x80 - 0x74];                       // +0x74 unproven
    RootMotion rootMotion;                          // +0x80 (0x00A60BD8 lea ecx,[esi+0x80];
                                                    // RootMotion::RootMotion 0x00A65B70)
    AnimTbi *transitionMap;                         // +0xF0
    Multithreading::Mutex mutex;                    // +0xF4
    std::multimap<ECBase::ECString, FMOD::Event *> clipSoundHandles; // +0x114
    ECBase::ECString currentAnimName;                         // +0x120
    int currentAnimId;                                        // +0x13C
    int nextAnimId;                                           // +0x140
    int previousAnimId;                                       // +0x144
    float speed;                                              // +0x148
    float blend;                                              // +0x14C
    int ownerLodLevel;                                        // +0x150
    int currentLodLevel;                                      // +0x154
    unsigned int requestedLodMask;                            // +0x158
    unsigned int unavailableLevels;                           // +0x15C
    // +0x160: OnModelActivated 0x00A5D6A7 calls it __cdecl with (+0x164, its
    // state argument) (add esp,8); CCCreature::SetAppearance 0x006C1400 stores
    // its callback and the creature's object id there
    void(__cdecl *modelActivatedCallback)(unsigned int arg, int state);
    unsigned int modelActivatedCallbackArg;                // +0x164
    ECBase::ECDynArray<ECBase::ECString> lodModelNames[4]; // +0x168
    bool voiceAtListener;                                  // +0x1A8
    char pad_1A9[3];
    SoundEventInstance *voiceEvent;    // +0x1AC
    SoundEmitter *voiceEmitter;        // +0x1B0
    ECBase::ECString faceAnimName;     // +0x1B4
    ECBase::ECString previousRootTree; // +0x1D0
    ECBase::ECString currentRootTree;  // +0x1EC
    AnimWeightRequests weightRequests; // +0x208
};

typedef char AnimBase_flags_at_0x10[offsetof(AnimBase, flags) == 0x10 ? 1 : -1];
typedef char AnimBase_rootMotion_at_0x80[offsetof(AnimBase, rootMotion) == 0x80 ? 1 : -1];
typedef char AnimBase_transitionMap_at_0xF0[offsetof(AnimBase, transitionMap) == 0xF0 ? 1 : -1];
typedef char AnimBase_currentAnimId_at_0x13C[offsetof(AnimBase, currentAnimId) == 0x13C ? 1 : -1];
typedef char AnimBase_size_must_be_0x230[sizeof(AnimBase) == 0x230 ? 1 : -1];
typedef char AnimBase_treeNames_at_0x64[offsetof(AnimBase, treeNames) == 0x64 ? 1 : -1];
typedef char AnimBase_mutex_at_0xF4[offsetof(AnimBase, mutex) == 0xF4 ? 1 : -1];
typedef char AnimBase_clipSoundHandles_at_0x114[offsetof(AnimBase, clipSoundHandles) == 0x114 ? 1 : -1];
typedef char AnimBase_currentAnimName_at_0x120[offsetof(AnimBase, currentAnimName) == 0x120 ? 1 : -1];
typedef char AnimBase_lodModelNames_at_0x168[offsetof(AnimBase, lodModelNames) == 0x168 ? 1 : -1];
typedef char AnimBase_faceAnimName_at_0x1B4[offsetof(AnimBase, faceAnimName) == 0x1B4 ? 1 : -1];
typedef char AnimBase_weightRequests_at_0x208[offsetof(AnimBase, weightRequests) == 0x208 ? 1 : -1];

// Include the real nested type after its enclosing class is declared.
#define DAO_ANIMBASE_CLASS_DECLARED
#include "AnimBase/ClipEventsEntry.h"
#undef DAO_ANIMBASE_CLASS_DECLARED
