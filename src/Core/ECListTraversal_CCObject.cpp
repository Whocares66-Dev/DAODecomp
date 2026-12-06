#include "PCH/CorePCH.h"
#include "ECBase/ECList.h"
#include "ECFileAccess/DirectoryEntry.h"
#include "TwoDimArrayCache.h"

class CAIEvent;

class Command;

class SubAction;

template __declspec(noinline) std::pair<std::list<unsigned int>::iterator, bool>::pair();

template __declspec(noinline) std::pair<std::list<CAIEvent *>::iterator, bool>::pair();

template __declspec(noinline) std::pair<std::list<Command *>::iterator, bool>::pair();

template __declspec(noinline) std::pair<std::list<SubAction *>::iterator, bool>::pair();

template __declspec(noinline) std::pair<std::list<TwoDimArrayCache::Entry *>::iterator, bool>::pair();

template <class T> T &ECBase::ECList<T>::front()
{
    Cursor cursor;
    return *GetFirst(&cursor);
}

template CAIEvent *&ECBase::ECList<CAIEvent *>::front();

template Command *&ECBase::ECList<Command *>::front();

template SubAction *&ECBase::ECList<SubAction *>::front();

template TwoDimArrayCache::Entry *&ECBase::ECList<TwoDimArrayCache::Entry *>::front();

// FUNCTION: 0x00697BF0 ECBase::ECList<unsigned int>::front
template unsigned int &ECBase::ECList<unsigned int>::front();
