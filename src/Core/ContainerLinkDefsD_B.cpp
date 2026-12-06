#include "PCH/CorePCH.h"
#include "WStringMap.h"
#include "Multithreading/SynchSafePointer.h"

namespace Animation
{
class AnimationTree;
} // namespace Animation

namespace Graphics
{
class Texture;
} // namespace Graphics

// Bucket B (/Z7) explicit instantiations split out from ContainerLinkDefsD.cpp so
// Bucket B WStringMap methods do not fold with Bucket A instantiations.

// FUNCTION: 0x00458A20 WStringMap<Multithreading::SynchSafePointer<Animation::AnimationTree> >::~WStringMap
template WStringMap<Multithreading::SynchSafePointer<Animation::AnimationTree> >::~WStringMap();

template WStringMap<Multithreading::SynchSafePointer<Graphics::Texture> >::~WStringMap();

// Renderer::s_sharedTargets (the exe folds these with the instantiations above).
template WStringMap<Multithreading::SynchSafePointer<int> >::WStringMap(Multithreading::SynchSafePointer<int>);

template WStringMap<Multithreading::SynchSafePointer<int> >::~WStringMap();
