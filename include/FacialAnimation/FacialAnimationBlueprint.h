#pragma once
#include "Graphics/IMemoryFootprint.h"
#include "ECBase/ECString.h"
#include "ECBase/ECStringHashParams.h"
#include "ECBase/ECHashMap.h"

namespace OC3Ent
{
namespace Face
{
class FxActor;
}
} // namespace OC3Ent

namespace FacialAnimation
{
class IFacialAnimationBlueprint : public Graphics::IMemoryFootprint
{
};

class FacialAnimationBlueprint : public IFacialAnimationBlueprint
{
  public:
    virtual ~FacialAnimationBlueprint();               // 0x0084D720
    virtual void GetMemoryFootprint(int *, int *);     // 0x0084D660
    virtual int GetBoneIndex(ECBase::ECString *);                  // 0x0084D6D0
    virtual unsigned int vf0C();                       // 0x0041F060
    FacialAnimationBlueprint(OC3Ent::Face::FxActor *); // 0x0084D4F0

    OC3Ent::Face::FxActor *actor;                          // +0x04
    ECBase::ECHashMap<ECBase::ECString, unsigned int> boneIndices; // +0x08
};
} // namespace FacialAnimation
