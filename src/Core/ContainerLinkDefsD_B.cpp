#include "PCH/CorePCH.h"
#include "WStringMap.h"
#include "DefaultSet.h"
#include "Multithreading/SynchSafePointer.h"

namespace Animation
{
class AnimationTree;
} // namespace Animation

namespace Graphics
{
class Texture;
} // namespace Graphics

namespace Physics
{
class PhysicsActor;
} // namespace Physics

class GuiMovie;

// Bucket B (/Z7) explicit instantiations split out from ContainerLinkDefsD.cpp so
// Bucket B WStringMap/DefaultSet methods do not fold with Bucket A instantiations.

// FUNCTION: 0x00458A20 WStringMap<Multithreading::SynchSafePointer<Animation::AnimationTree> >::~WStringMap
template WStringMap<Multithreading::SynchSafePointer<Animation::AnimationTree> >::~WStringMap();

template <class T> DefaultSet<T>::DefaultSet(T defaultValue) : defaultValue(new T(defaultValue))
{
}

template <class T> DefaultSet<T>::~DefaultSet()
{
    delete defaultValue;
}

template <class T> void DefaultSet<T>::Insert(const T *value)
{
    set.insert(*value);
}

template <class T> bool DefaultSet<T>::Contains(const T *key)
{
    return set.find(*key) != set.end();
}

template <class T> typename DefaultSet<T>::Iterator DefaultSet<T>::Erase(Iterator &it)
{
    Iterator next;
    if (it.second)
    {
        it.second = false;
        next.first = set.erase(reinterpret_cast<typename Set::iterator &>(it.first));
        if (next.first != set.end())
            next.second = true;
    }
    return next;
}

template <class T> bool WStringMap<T>::Contains(const ECBase::ECString &key)
{
    return map.find(key) != map.end();
}

// FUNCTION: 0x00515030 DefaultSet<GuiMovie *>::DefaultSet
template DefaultSet<GuiMovie *>::DefaultSet(GuiMovie *);

template WStringMap<Multithreading::SynchSafePointer<Graphics::Texture> >::~WStringMap();

// Renderer::s_sharedTargets (the exe folds these with the instantiations above).
template WStringMap<Multithreading::SynchSafePointer<int> >::WStringMap(Multithreading::SynchSafePointer<int>);

template WStringMap<Multithreading::SynchSafePointer<int> >::~WStringMap();

// FUNCTION: 0x00569F00 WStringMap<unsigned int>::Contains
template bool WStringMap<unsigned int>::Contains(const ECBase::ECString &);

template DefaultSet<Physics::PhysicsActor *>::DefaultSet(Physics::PhysicsActor *);

template DefaultSet<Physics::PhysicsActor *>::~DefaultSet();

template void DefaultSet<Physics::PhysicsActor *>::Insert(Physics::PhysicsActor *const *);

// Out-of-line pair default constructor (0x005389F0) so DefaultSet<GuiMovie *>::Erase matches 0x00824B30 (110 bytes)
// and folds cleanly with DefaultSet<Physics::PhysicsActor *>::Erase.
template <>
inline __declspec(noinline) std::pair<std::multiset<GuiMovie *>::const_iterator, bool>::pair() : first(), second()
{
}

// FUNCTION: 0x008100C0 WStringMap<Multithreading::SynchSafePointer<Animation::AnimationTree> >::WStringMap
template WStringMap<Multithreading::SynchSafePointer<Animation::AnimationTree> >::WStringMap(
    Multithreading::SynchSafePointer<Animation::AnimationTree>);

// FUNCTION: 0x00827A30 DefaultSet<GuiMovie *>::~DefaultSet
template DefaultSet<GuiMovie *>::~DefaultSet();

// FUNCTION: 0x008704D0 DefaultSet<unsigned int>::Contains
template bool DefaultSet<unsigned int>::Contains(const unsigned int *);

// FUNCTION: 0x00870780 DefaultSet<unsigned int>::Insert
template void DefaultSet<unsigned int>::Insert(const unsigned int *);

// The GuiMovie* set's Erase, folded with PhysicsScene's 0x00824B30.
template DefaultSet<GuiMovie *>::Iterator DefaultSet<GuiMovie *>::Erase(Iterator &);
