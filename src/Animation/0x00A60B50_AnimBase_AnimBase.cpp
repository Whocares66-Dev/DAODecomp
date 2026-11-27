#include "AnimBase.h"
#include "AnimModelLods.h"

static __forceinline const Vector3& GetZeroVector()
{
    __pragma(inline_depth(0)) const Vector3& z = Vector3::Zero();
    __pragma(inline_depth(255)) return z;
}

// FUNCTION: 0x00A60B50
AnimBase::AnimBase()
    : flags(1), sceneInstance(0), modelLods(0),
      tintColor(GetZeroVector()),
      color(0.0f, 1.0f, 0.0f, 0.0f), treeRecords(0), treeNames(0), rootMotion(),
      transitionMap(0), mutex(true, 0), clipSoundHandles(), currentAnimName(),
      speed(0.0f), blend(0.0f), currentAnimId(0), nextAnimId(1), previousAnimId(0),
      ownerLodLevel(-1), requestedLodMask(0), unavailableLevels(0),
      modelActivatedCallback(0), modelActivatedCallbackArg(0),
      voiceAtListener(false), voiceEvent(0), voiceEmitter(0),
      faceAnimName(), previousRootTree(), currentRootTree(), weightRequests(this, 99)
{
    modelLods = new AnimModelLods(this);
}
