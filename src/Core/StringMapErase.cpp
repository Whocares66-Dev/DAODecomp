#include "PCH/CorePCH.h"
#include "StringMap.h"
#include "ECBase/ECString.h"
#include "ECBase/ECStringHashParams.h"
#include "VC8StringOperations.h"

namespace FacialAnimation
{
class FacialAnimationBlueprint;
} // namespace FacialAnimation

namespace OC3Ent
{
namespace Face
{
class FxAnimSet;
} // namespace Face
} // namespace OC3Ent

typedef StringMap<FacialAnimation::FacialAnimationBlueprint *, ECBase::ECString>::Map BlueprintKeyMap;
typedef StringMap<OC3Ent::Face::FxAnimSet *, ECBase::ECString>::Map AnimSetKeyMap;
typedef StringMap<void *, ECBase::ECString>::Map PointerKeyMap;

// FUNCTION: 0x00519FD0 stdext::_Hash<>::erase
template __declspec(noinline) BlueprintKeyMap::size_type BlueprintKeyMap::_Mybase::erase(const ECBase::ECString &);

template __declspec(noinline) AnimSetKeyMap::size_type AnimSetKeyMap::_Mybase::erase(const ECBase::ECString &);

template __declspec(noinline) PointerKeyMap::size_type PointerKeyMap::_Mybase::erase(const ECBase::ECString &);
