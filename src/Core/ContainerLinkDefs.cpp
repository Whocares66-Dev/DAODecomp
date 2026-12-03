#include "Console/ConsoleFunc.h"
#include "Core/ListQueue.h"
#include "Gff4/FlatRef.h"
#include "TwoDimArrayCache.h"
#include "WStringMap.h"
#include "GFxMovieView.h"
#include "GFxResource.h"

class Command;
class RIMTree;
namespace ECResMan
{
class ResourceSource;
}

// These queue destructors fold with the list destructor (0x005744E0).
template <> __forceinline ECBase::ECList<Command *>::~ECList()
{
}
template <> __forceinline ECBase::ECList<ECResMan::ResourceSource *>::~ECList()
{
}
template <> __forceinline ECBase::ECList<TwoDimArrayCache::Entry *>::~ECList()
{
}
template <> __forceinline ECBase::ECList<unsigned int>::~ECList()
{
}
template <> __forceinline ECBase::ECList<void *>::~ECList()
{
}

// The constructor of the list queues of pointers: one body in the exe (0x004C5C60, annotated with ListQueue<void *>
// in ListQueue.cpp); the inlined constructors of the three TwoDimArrayCache globals call this one.
template <class T> Core::ListQueue<T>::ListQueue(T fallback) : ECBase::ECList<T>(CopyFallback(), fallback)
{
}

template Core::ListQueue<TwoDimArrayCache::Entry *>::ListQueue(TwoDimArrayCache::Entry *);

template <class T> Core::ListQueue<T>::~ListQueue() throw()
{
}

template Core::ListQueue<Command *>::~ListQueue();
template Core::ListQueue<ECResMan::ResourceSource *>::~ListQueue();
template Core::ListQueue<TwoDimArrayCache::Entry *>::~ListQueue();
template Core::ListQueue<unsigned int>::~ListQueue();
template Core::ListQueue<void *>::~ListQueue();

template <class T> WStringMap<T>::~WStringMap()
{
}

template WStringMap<Console::ConsoleFunc *>::~WStringMap();
template WStringMap<GPtr<GFxMovieView> >::~WStringMap();
template WStringMap<GPtr<GFxResource> >::~WStringMap();
template WStringMap<Gff4::FlatRef>::~WStringMap();
template WStringMap<RIMTree *>::~WStringMap();
template WStringMap<int>::~WStringMap();
template WStringMap<void *>::~WStringMap();
