#include "PCH/CorePCH.h"
#include "WStringMap.h"
#include "Multithreading/SynchSafePointer.h"

namespace Animation
{
class AnimationTree;
} // namespace Animation

// Bucket B (/Z7) explicit instantiation split out from ContainerLinkDefsD.cpp so
// Bucket B WStringMap methods do not fold with Bucket A instantiations.

// FUNCTION: 0x00458A20 WStringMap<Multithreading::SynchSafePointer<Animation::AnimationTree> >::~WStringMap
template WStringMap<Multithreading::SynchSafePointer<Animation::AnimationTree> >::~WStringMap();
