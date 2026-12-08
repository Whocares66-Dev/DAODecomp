#pragma once
#include "CCVisualEffectPool.h"
#include "Math/Vector4f.h"
#include "VisualEffectParams.h"
#include "ECBase/ECDynArray.h"
#include <utility>
#include <vector>
namespace Graphics { class IBaseObject; }
class AnimationEvent;
class CCObject;

namespace GraphicsStructures
{
class Object;
}

class VfxManager
{
  public:
    // One effect kept for reuse: the tick it was kept at, and the effect. The
    // default constructor leaves both words unset (the array's count
    // constructor 0x0079DEA0 and Clear 0x0079E110 pass an unset element to
    // resize).
    struct KeptEffect
    {
        KeptEffect()
        {
        }
        unsigned int first;
        CCVisualEffect *second;
    };

    bool AddEffectToScene(void *effect,
                          Graphics::IBaseObject *ownerInterface); // 0x0079D410
    void StartCameraShake(int durationMs, float a, float b, float c,
                          float d);                 // 0x0079D4D0
    bool SyncEffectToOwner(CCVisualEffect *effect); // 0x0079D580
    bool AttachToOwnerModel(void *effect, unsigned int ownerId,
                            Graphics::IBaseObject *ownerModel); // 0x0079D690
    CCVisualEffect *Find(unsigned int id);     // 0x0079D780
    void StartHeldEffect(unsigned int handle); // 0x0079D810
    bool DetonateEmitter(AnimationEvent *event); // 0x0079D850
    void FinishPlacement(CCVisualEffect **effectHolder, unsigned int ownerId, bool loaded,
                         Graphics::IBaseObject *crustTarget);                                                               // 0x0079D9F0
    void LoadAndPlace(CCVisualEffect **effectHolder, VisualEffectParams *descriptor, Graphics::IBaseObject *crustTarget, float size); // 0x0079DB90
    void DestroyEffect(CCVisualEffect *effect);                                                            // 0x0079DF10
    void DestroyAllEffects();                                                                              // 0x0079E0B0
    bool DestroyEffectIfFinished(AnimationEvent *event);                                                         // 0x0079E3A0
    bool StopEffect(CCVisualEffect *effect, bool immediate);                                               // 0x0079E3E0
    void ReleaseListedEffects();                                                                           // 0x0079E460
    void CollectEffectsOfObject(unsigned int objectId,
                                ECBase::ECDynArray<CCVisualEffect *> *outVector); // 0x0079E4C0
    void MoveAttachedEffects(GraphicsStructures::Object *fromObject,
                             GraphicsStructures::Object *toObject); // 0x0079E580
    VfxManager();                                                   // 0x0079E790
    static VfxManager *Get();                                       // 0x0079E820
    CCVisualEffect *CreateEffect(VisualEffectParams *descriptor, int heldMode, const Math::Vector4f *pos,
                                 const Math::Vector4f *dir,
                                 Graphics::IBaseObject * crustTarget);                        // 0x0079E8A0
    bool HandleAnimationEvent(AnimationEvent *event);                         // 0x0079EAA0
    bool OnAnimationEvent8(void *event);                                  // 0x0091FC50 (folded Stub::ReturnFalse_4)
    void Remove(unsigned int id, bool flag);                              // 0x0079EAE0
    void DispatchAnimationEvents();                                       // 0x0079EB00
    void RemoveEffectsOfObject(unsigned int objectId, bool flag);         // 0x0079EC20
    void ApplyRemoteMaterial(unsigned int effectHandle);                  // 0x0079ECA0 (this unread)
    int Place(VisualEffectParams *params, int id, int mode, const Math::Vector4f *pos, const Math::Vector4f *dir,
              Graphics::IBaseObject * arg);                           // 0x0079EDC0
    void Update(float dt, bool forceWhilePaused); // 0x0079EE20
    void DuplicateAttachedEffects(GraphicsStructures::Object *fromObject, GraphicsStructures::Object *toObject,
                                  int ownerId,
                                  ECBase::ECDynArray<int> *idFilter); // 0x0079EF50

    ChunkPool<CCVisualEffect> pool;                // +0x00
    ECBase::ECDynArray<CCVisualEffect *> list44;   // +0x44: the live effects
    ECBase::ECDynArray<unsigned int> pendingLoads; // +0x54
    ECBase::ECDynArray<KeptEffect> kept;           // +0x64: (tick, effect) kept for reuse
    unsigned int keptCap;                          // +0x74
    bool flag78;                                   // +0x78
};
