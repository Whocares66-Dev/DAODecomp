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

template <class T> inline __declspec(noinline) T *ECBase::ECList<T>::GetFirst(Cursor *cursor)
{
    if (empty())
    {
        cursor->second = false;
        return &defaultValue;
    }
    cursor->first = begin();
    cursor->second = true;
    return &*cursor->first;
}

template <class T> T &ECBase::ECList<T>::front()
{
    Cursor cursor;
    return *GetFirst(&cursor);
}

// FUNCTION: 0x00697BF0 ECBase::ECList<unsigned int>::front
template unsigned int &ECBase::ECList<unsigned int>::front();
template CAIEvent *&ECBase::ECList<CAIEvent *>::front();
template Command *&ECBase::ECList<Command *>::front();
template SubAction *&ECBase::ECList<SubAction *>::front();
template TwoDimArrayCache::Entry *&ECBase::ECList<TwoDimArrayCache::Entry *>::front();

// FUNCTION: 0x00406030
template <> ECFileAccess::DirectoryEntry *ECBase::ECList<ECFileAccess::DirectoryEntry>::GetNext(Cursor *cursor)
{
    if (cursor->second)
    {
        ++cursor->first;
        if (cursor->first == end())
        {
            cursor->second = false;
        }
        else
        {
            return &*cursor->first;
        }
    }
    return &defaultValue;
}

// FUNCTION: 0x006AD400
template <> Command **ECBase::ECList<Command *>::GetPrev(Cursor *cursor)
{
    if (cursor->second)
    {
        if (cursor->first == begin())
        {
            cursor->second = false;
        }
        else
        {
            return &*--cursor->first;
        }
    }
    return &defaultValue;
}

// FUNCTION: 0x0071C190
template <> Command **ECBase::ECList<Command *>::GetNext_0xC(Cursor *cursor)
{
    if (cursor->second)
    {
        ++cursor->first;
        if (cursor->first == end())
        {
            cursor->second = false;
        }
        else
        {
            return &*cursor->first;
        }
    }
    return &defaultValue;
}
