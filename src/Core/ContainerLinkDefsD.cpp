#include "WStringMap.h"
#include "DefaultSet.h"
#include "Multithreading/SynchSafePointer.h"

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


// The destructors below release their default value through the body the exe
// folds per family (Texture's Release, 0x00538F30).
#pragma comment(linker, "/alternatename:?Release@?$SynchSafePointer@VModelAnimation@Animation@@@Multithreading@@QAEXXZ=?Release@?$SynchSafePointer@VTexture@Graphics@@@Multithreading@@QAEXXZ")
#pragma comment(linker, "/alternatename:?Release@?$SynchSafePointer@VMaterialObject@Graphics@@@Multithreading@@QAEXXZ=?Release@?$SynchSafePointer@VTexture@Graphics@@@Multithreading@@QAEXXZ")

// The name-keyed caches of safe pointers (AnimationManager, MaterialObjectManager,
// TextureManager): the constructor and destructor stay out of line, one body for
// every instantiation of 8-byte values.
template <class T> WStringMap<T>::WStringMap(T defaultValue)
{
    this->defaultValue = defaultValue;
}

template <class T> WStringMap<T>::~WStringMap()
{
}

// FUNCTION: 0x008100C0 WStringMap<Multithreading::SynchSafePointer<Animation::AnimationTree> >::WStringMap
template WStringMap<Multithreading::SynchSafePointer<Animation::AnimationTree> >::WStringMap(
    Multithreading::SynchSafePointer<Animation::AnimationTree>);

// FUNCTION: 0x00458A20 WStringMap<Multithreading::SynchSafePointer<Animation::AnimationTree> >::~WStringMap
template WStringMap<Multithreading::SynchSafePointer<Animation::AnimationTree> >::~WStringMap();
template WStringMap<Multithreading::SynchSafePointer<Graphics::MaterialObject> >::~WStringMap();
template WStringMap<Multithreading::SynchSafePointer<Animation::ModelAnimation> >::~WStringMap();
template WStringMap<Multithreading::SynchSafePointer<Graphics::Texture> >::~WStringMap();

// The string-keyed maps' out-of-line members, one body per value size, defined
// here for the instantiations the engine's callers use.
namespace Console
{
class ConsoleFunc;
}
namespace EclipsePrivate
{
class CategoryData;
class CContentBank;
} // namespace EclipsePrivate
struct CategoryDuckingEvent;
class SoundEventInstance;
class AnimTbi;
class RIMTree;
namespace ECBase
{
template <class T> class ECDynArray;
}

template <class T> bool WStringMap<T>::Insert(const ECBase::ECString &key, const T &value)
{
    return map.insert(typename Map::value_type(key, value)).second;
}

template <class T> bool WStringMap<T>::Contains(const ECBase::ECString &key)
{
    return map.find(key) != map.end();
}

template <class T> T &WStringMap<T>::GetOrDefault(const ECBase::ECString &key)
{
    typename Map::const_iterator found = map.find(key);
    return found != map.end() ? const_cast<T &>(found->second) : defaultValue;
}

// FUNCTION: 0x005B8710 WStringMap<int>::WStringMap
template WStringMap<int>::WStringMap(int);
template WStringMap<EclipsePrivate::CategoryData *>::WStringMap(EclipsePrivate::CategoryData *);
template WStringMap<CategoryDuckingEvent *>::WStringMap(CategoryDuckingEvent *);
template WStringMap<ECBase::ECDynArray<SoundEventInstance *> *>::WStringMap(ECBase::ECDynArray<SoundEventInstance *> *);
template WStringMap<EclipsePrivate::CContentBank *>::WStringMap(EclipsePrivate::CContentBank *);

// FUNCTION: 0x00A5E9F0 WStringMap<EclipsePrivate::CategoryData *>::Find
template WStringMap<EclipsePrivate::CategoryData *>::FindResult WStringMap<EclipsePrivate::CategoryData *>::Find(
    const ECBase::ECString &);
template WStringMap<CategoryDuckingEvent *>::FindResult WStringMap<CategoryDuckingEvent *>::Find(const ECBase::ECString &);
template WStringMap<ECBase::ECDynArray<SoundEventInstance *> *>::FindResult WStringMap<
    ECBase::ECDynArray<SoundEventInstance *> *>::Find(const ECBase::ECString &);
template WStringMap<EclipsePrivate::CContentBank *>::FindResult WStringMap<EclipsePrivate::CContentBank *>::Find(
    const ECBase::ECString &);

// FUNCTION: 0x00A5FEE0 WStringMap<int>::Insert
template bool WStringMap<int>::Insert(const ECBase::ECString &, const int &);
template bool WStringMap<unsigned int>::Insert(const ECBase::ECString &, const unsigned int &);
template bool WStringMap<EclipsePrivate::CategoryData *>::Insert(const ECBase::ECString &,
                                                                 EclipsePrivate::CategoryData *const &);
template bool WStringMap<CategoryDuckingEvent *>::Insert(const ECBase::ECString &, CategoryDuckingEvent *const &);
template bool WStringMap<ECBase::ECDynArray<SoundEventInstance *> *>::Insert(
    const ECBase::ECString &, ECBase::ECDynArray<SoundEventInstance *> *const &);

// FUNCTION: 0x006003E0 WStringMap<int>::GetOrDefault
template int &WStringMap<int>::GetOrDefault(const ECBase::ECString &);
template unsigned int &WStringMap<unsigned int>::GetOrDefault(const ECBase::ECString &);
template AnimTbi *&WStringMap<AnimTbi *>::GetOrDefault(const ECBase::ECString &);
template Console::ConsoleFunc *&WStringMap<Console::ConsoleFunc *>::GetOrDefault(const ECBase::ECString &);
template RIMTree *&WStringMap<RIMTree *>::GetOrDefault(const ECBase::ECString &);

// FUNCTION: 0x00569F00 WStringMap<unsigned int>::Contains
template bool WStringMap<unsigned int>::Contains(const ECBase::ECString &);
template bool WStringMap<float>::Contains(const ECBase::ECString &);

// The engine's default-valued sets, out of line per element type: the owners'
// iteration, lookup and insert calls (GuiMovie* and PhysicsActor*, and the
// 4-byte keys of CCCreature's id sets).
class GuiMovie;
namespace Physics
{
class PhysicsActor;
}

template <class T> DefaultSet<T>::DefaultSet(T defaultValue) : defaultValue(new T(defaultValue))
{
}

template <class T> DefaultSet<T>::~DefaultSet()
{
    delete defaultValue;
}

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

template <class T> void DefaultSet<T>::Insert(const T *value)
{
    set.insert(*value);
}

// FUNCTION: 0x00515030 DefaultSet<GuiMovie *>::DefaultSet
template DefaultSet<GuiMovie *>::DefaultSet(GuiMovie *);
template DefaultSet<Physics::PhysicsActor *>::DefaultSet(Physics::PhysicsActor *);

// FUNCTION: 0x00827A30 DefaultSet<GuiMovie *>::~DefaultSet
template DefaultSet<GuiMovie *>::~DefaultSet();
template DefaultSet<Physics::PhysicsActor *>::~DefaultSet();

// FUNCTION: 0x006CF410 DefaultSet<int>::DefaultSet
template DefaultSet<int>::DefaultSet(int);

// FUNCTION: 0x006B10B0 DefaultSet<int>::operator=
template DefaultSet<int> &DefaultSet<int>::operator=(const DefaultSet<int> &);

// FUNCTION: 0x008704D0 DefaultSet<unsigned int>::Contains
template bool DefaultSet<unsigned int>::Contains(const unsigned int *);
template bool DefaultSet<int>::Contains(const int *);

// FUNCTION: 0x00870780 DefaultSet<unsigned int>::Insert
template void DefaultSet<unsigned int>::Insert(const unsigned int *);
template void DefaultSet<Physics::PhysicsActor *>::Insert(Physics::PhysicsActor *const *);

// FUNCTION: 0x006B1120 DefaultSet<int>::Insert
template void DefaultSet<int>::Insert(const int *);
