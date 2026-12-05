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

// FUNCTION: 0x00406030
template <>
inline __declspec(noinline) ECFileAccess::DirectoryEntry *ECBase::ECList<ECFileAccess::DirectoryEntry>::GetNext(
    Cursor *cursor)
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

template CAIEvent *&ECBase::ECList<CAIEvent *>::front();

template Command *&ECBase::ECList<Command *>::front();

template SubAction *&ECBase::ECList<SubAction *>::front();

template TwoDimArrayCache::Entry *&ECBase::ECList<TwoDimArrayCache::Entry *>::front();

// FUNCTION: 0x00697BF0 ECBase::ECList<unsigned int>::front
template unsigned int &ECBase::ECList<unsigned int>::front();

ECFileAccess::DirectoryEntry *dao_emit_DirectoryEntry_GetNext(ECBase::ECList<ECFileAccess::DirectoryEntry> *list,
                                                              ECBase::ECList<ECFileAccess::DirectoryEntry>::Cursor *c)
{
    return list->GetNext(c);
}

// FUNCTION: 0x006AD400
template <> inline __declspec(noinline) Command **ECBase::ECList<Command *>::GetPrev(Cursor *cursor)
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

extern __declspec(selectany) Command **(ECBase::ECList<Command *>::*const g_emit_ECListCommand_GetPrev)(
    ECBase::ECList<Command *>::Cursor *) = &ECBase::ECList<Command *>::GetPrev;

// FUNCTION: 0x0071C190
template <> inline __declspec(noinline) Command **ECBase::ECList<Command *>::GetNext_0xC(Cursor *cursor)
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

extern __declspec(selectany) Command **(ECBase::ECList<Command *>::*const g_emit_ECListCommand_GetNext_0xC)(
    ECBase::ECList<Command *>::Cursor *) = &ECBase::ECList<Command *>::GetNext_0xC;
