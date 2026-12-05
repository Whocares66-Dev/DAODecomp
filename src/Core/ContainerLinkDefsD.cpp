#include "WStringMap.h"
#include "DefaultSet.h"
#include "Multithreading/SynchSafePointer.h"
#include "AnimBase.h"
#include "Resource.h"

namespace Animation
{
class AnimationTree;

class ModelAnimation;

} // namespace Animation

namespace Graphics
{
class MaterialObject;

class Texture;

} // namespace Graphics
// The name-keyed caches of safe pointers (AnimationManager, MaterialObjectManager,
// TextureManager): the constructor and destructor stay out of line, one body for
// every instantiation of 8-byte values.

// FUNCTION: 0x00458A20 WStringMap<Multithreading::SynchSafePointer<Animation::AnimationTree> >::~WStringMap
template WStringMap<Multithreading::SynchSafePointer<Animation::AnimationTree> >::~WStringMap();

// The engine's default-valued sets, out of line per element type: the owners'
// iteration, lookup and insert calls (GuiMovie* and PhysicsActor*, and the
// 4-byte keys of CCCreature's id sets).
class GuiMovie;

template <class T> DefaultSet<T>::DefaultSet(T defaultValue) : defaultValue(new T(defaultValue))
{
}

template <class T> DefaultSet<T>::~DefaultSet()
{
    delete defaultValue;
}

// FUNCTION: 0x00515030 DefaultSet<GuiMovie *>::DefaultSet
template DefaultSet<GuiMovie *>::DefaultSet(GuiMovie *);

template WStringMap<Multithreading::SynchSafePointer<Graphics::Texture> >::~WStringMap();

// Renderer::s_sharedTargets (the exe folds these with the instantiations above).
template WStringMap<Multithreading::SynchSafePointer<int> >::WStringMap(Multithreading::SynchSafePointer<int>);

template WStringMap<Multithreading::SynchSafePointer<int> >::~WStringMap();

// The string-keyed maps' out-of-line members, one body per value size, defined
// here for the instantiations the engine's callers use.

namespace Console
{
class ConsoleFunc;

} // namespace Console

namespace EclipsePrivate
{
struct CategoryData;

class CContentBank;

} // namespace EclipsePrivate
struct CategoryDuckingEvent;

class SoundEventInstance;

class AnimTbi;

class RIMTree;

namespace ECBase
{
template <class T> class ECDynArray;

} // namespace ECBase
template <class T> bool WStringMap<T>::Contains(const ECBase::ECString &key)
{
    return map.find(key) != map.end();
}

template WStringMap<EclipsePrivate::CategoryData *>::WStringMap(EclipsePrivate::CategoryData *);

template WStringMap<CategoryDuckingEvent *>::WStringMap(CategoryDuckingEvent *);

template WStringMap<ECBase::ECDynArray<SoundEventInstance *> *>::WStringMap(ECBase::ECDynArray<SoundEventInstance *> *);

template WStringMap<EclipsePrivate::CContentBank *>::WStringMap(EclipsePrivate::CContentBank *);

// FUNCTION: 0x00569F00 WStringMap<unsigned int>::Contains
template bool WStringMap<unsigned int>::Contains(const ECBase::ECString &);

// FUNCTION: 0x005B8710 WStringMap<int>::WStringMap
template WStringMap<int>::WStringMap(int);

template WStringMap<CategoryDuckingEvent *>::FindResult WStringMap<CategoryDuckingEvent *>::Find(
    const ECBase::ECString &);

template WStringMap<ECBase::ECDynArray<SoundEventInstance *> *>::FindResult WStringMap<
    ECBase::ECDynArray<SoundEventInstance *> *>::Find(const ECBase::ECString &);

template WStringMap<EclipsePrivate::CContentBank *>::FindResult WStringMap<EclipsePrivate::CContentBank *>::Find(
    const ECBase::ECString &);

// FUNCTION: 0x006003E0 WStringMap<int>::GetOrDefault
template int &WStringMap<int>::GetOrDefault(const ECBase::ECString &);

template bool WStringMap<unsigned int>::Insert(const ECBase::ECString &, const unsigned int &);

template bool WStringMap<EclipsePrivate::CategoryData *>::Insert(const ECBase::ECString &,
                                                                 EclipsePrivate::CategoryData *const &);

template bool WStringMap<CategoryDuckingEvent *>::Insert(const ECBase::ECString &, CategoryDuckingEvent *const &);

template bool WStringMap<ECBase::ECDynArray<SoundEventInstance *> *>::Insert(
    const ECBase::ECString &, ECBase::ECDynArray<SoundEventInstance *> *const &);

namespace Physics
{
class PhysicsActor;

} // namespace Physics
template DefaultSet<Physics::PhysicsActor *>::DefaultSet(Physics::PhysicsActor *);

template DefaultSet<Physics::PhysicsActor *>::~DefaultSet();

template DefaultSet<unsigned long>::DefaultSet(unsigned long);

template DefaultSet<unsigned long>::~DefaultSet();

// FUNCTION: 0x006B10B0 DefaultSet<int>::operator=
template DefaultSet<int> &DefaultSet<int>::operator=(const DefaultSet<int> &);

template unsigned int &WStringMap<unsigned int>::GetOrDefault(const ECBase::ECString &);

template AnimTbi *&WStringMap<AnimTbi *>::GetOrDefault(const ECBase::ECString &);

template Console::ConsoleFunc *&WStringMap<Console::ConsoleFunc *>::GetOrDefault(const ECBase::ECString &);

template RIMTree *&WStringMap<RIMTree *>::GetOrDefault(const ECBase::ECString &);

template <class T> void DefaultSet<T>::Insert(const T *value)
{
    set.insert(*value);
}

template void DefaultSet<Physics::PhysicsActor *>::Insert(Physics::PhysicsActor *const *);

// Out-of-line pair default constructor (0x005389F0) so DefaultSet<GuiMovie *>::Erase matches 0x00824B30 (110 bytes)
// and folds cleanly with DefaultSet<Physics::PhysicsActor *>::Erase.
template <>
inline __declspec(noinline) std::pair<std::multiset<GuiMovie *>::const_iterator, bool>::pair() : first(), second()
{
}

// FUNCTION: 0x006B1120 DefaultSet<unsigned long>::Insert
template void DefaultSet<unsigned long>::Insert(const unsigned long *);

template bool WStringMap<float>::Contains(const ECBase::ECString &);

template <class T> DefaultSet<T> &DefaultSet<T>::operator=(const DefaultSet &other)
{
    if (this != &other)
    {
        set = other.set;
    }
    delete defaultValue;
    defaultValue = new T(*other.defaultValue);
    return *this;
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

// FUNCTION: 0x006CF410 DefaultSet<int>::DefaultSet
template DefaultSet<int>::DefaultSet(int);

// FUNCTION: 0x006CF4A0 DefaultSet<int>::~DefaultSet
template DefaultSet<int>::~DefaultSet();

// FUNCTION: 0x008100C0 WStringMap<Multithreading::SynchSafePointer<Animation::AnimationTree> >::WStringMap
template WStringMap<Multithreading::SynchSafePointer<Animation::AnimationTree> >::WStringMap(
    Multithreading::SynchSafePointer<Animation::AnimationTree>);

// FUNCTION: 0x00827A30 DefaultSet<GuiMovie *>::~DefaultSet
template DefaultSet<GuiMovie *>::~DefaultSet();

// FUNCTION: 0x008704D0 DefaultSet<unsigned int>::Contains
template bool DefaultSet<unsigned int>::Contains(const unsigned int *);

template DefaultSet<unsigned long> &DefaultSet<unsigned long>::operator=(const DefaultSet<unsigned long> &);

// FUNCTION: 0x00870780 DefaultSet<unsigned int>::Insert
template void DefaultSet<unsigned int>::Insert(const unsigned int *);

template bool DefaultSet<unsigned long>::Contains(const unsigned long *);

// FUNCTION: 0x00A5E9F0 WStringMap<EclipsePrivate::CategoryData *>::Find
template WStringMap<EclipsePrivate::CategoryData *>::FindResult WStringMap<EclipsePrivate::CategoryData *>::Find(
    const ECBase::ECString &);

// The GuiMovie* set's Erase, folded with PhysicsScene's 0x00824B30.
template DefaultSet<GuiMovie *>::Iterator DefaultSet<GuiMovie *>::Erase(Iterator &);

// FUNCTION: 0x00A5FEE0 WStringMap<int>::Insert
template bool WStringMap<int>::Insert(const ECBase::ECString &, const int &);

// The engine's global string maps of pointer and 4-byte values (Resource::s_processors, InputMapper::s_keyCodesByName,
// AnimBase::s_treesByName, AnimTbi::s_cache, g_audioCategoryTable): the exe folds their constructors into
// 0x005B8710 and their destructors into one body per value size.
class AnimTbi;

template WStringMap<ResourceProcessor *>::WStringMap(ResourceProcessor *);

template WStringMap<ResourceProcessor *>::~WStringMap();

template WStringMap<unsigned int>::WStringMap(unsigned int);

template WStringMap<unsigned int>::~WStringMap();

template WStringMap<AnimBase::TreeClipCache *>::WStringMap(AnimBase::TreeClipCache *);

template WStringMap<AnimBase::TreeClipCache *>::~WStringMap();

template WStringMap<AnimTbi *>::WStringMap(AnimTbi *);

template WStringMap<AnimTbi *>::~WStringMap();

template WStringMap<EclipsePrivate::CategoryData *>::~WStringMap();

template WStringMap<RIMTree *>::WStringMap(RIMTree *);

template WStringMap<RIMTree *>::~WStringMap();

template bool WStringMap<RIMTree *>::Insert(const ECBase::ECString &, RIMTree *const &);

template bool WStringMap<ResourceProcessor *>::Insert(const ECBase::ECString &, ResourceProcessor *const &);

template ResourceProcessor *&WStringMap<ResourceProcessor *>::GetOrDefault(const ECBase::ECString &);
