#include "PCH/CorePCH.h"
#include "WStringMap.h"
#include "AnimBase.h"
#include "Resource.h"

// Bucket A (no debug info) explicit instantiations of WStringMap.
// Bucket B (/Z7) instantiations live in ContainerLinkDefsD_B.cpp.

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

// FUNCTION: 0x005B8710 WStringMap<int>::WStringMap
template WStringMap<int>::WStringMap(int);

template WStringMap<CategoryDuckingEvent *>::FindResult WStringMap<CategoryDuckingEvent *>::Find(
    const ECBase::ECString &);

template WStringMap<ECBase::ECDynArray<SoundEventInstance *> *>::FindResult WStringMap<
    ECBase::ECDynArray<SoundEventInstance *> *>::Find(const ECBase::ECString &);

template WStringMap<EclipsePrivate::CContentBank *>::FindResult WStringMap<EclipsePrivate::CContentBank *>::Find(
    const ECBase::ECString &);

template bool WStringMap<EclipsePrivate::CategoryData *>::Insert(const ECBase::ECString &,
                                                                 EclipsePrivate::CategoryData *const &);

template bool WStringMap<CategoryDuckingEvent *>::Insert(const ECBase::ECString &, CategoryDuckingEvent *const &);

template bool WStringMap<ECBase::ECDynArray<SoundEventInstance *> *>::Insert(
    const ECBase::ECString &, ECBase::ECDynArray<SoundEventInstance *> *const &);

template AnimTbi *&WStringMap<AnimTbi *>::GetOrDefault(const ECBase::ECString &);

template Console::ConsoleFunc *&WStringMap<Console::ConsoleFunc *>::GetOrDefault(const ECBase::ECString &);

template RIMTree *&WStringMap<RIMTree *>::GetOrDefault(const ECBase::ECString &);

template bool WStringMap<float>::Contains(const ECBase::ECString &);

// The engine's global string maps of pointer and 4-byte values (Resource::s_processors, InputMapper::s_keyCodesByName,
// AnimBase::s_treesByName, AnimTbi::s_cache, g_audioCategoryTable): the exe folds their constructors into
// 0x005B8710 and their destructors into one body per value size.
template WStringMap<ResourceProcessor *>::WStringMap(ResourceProcessor *);

template WStringMap<ResourceProcessor *>::~WStringMap();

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
