#pragma once
#include "ECBase/ECList.h"

namespace Core
{
// The engine's queue, 0x10 bytes: an ECBase::ECList (a VC8 std::list, then the
// fallback element at +0xC). Its constructor 0x004C5C60 stores the fallback
// (0x004C5C6F); PopFront 0x005671E0 returns it when empty (0x00567219).
// ISceneInstance::GetObjects hands its queue out as the ECList.
template <class T> class ListQueue : public ECBase::ECList<T>
{
  public:
    ListQueue(T fallback = T());       // 0x004C5C60
    ListQueue(const ListQueue &other); // 0x007D7B80 (<unsigned int>)
    // 0x007D9FF0 (<unsigned int>): out of line in both its callers, the Map<?, ListQueue<unsigned int>>
    // constructors 0x007DF5D0 and 0x0087CFB0 (the list's assignment, then the fallback)
    ListQueue &operator=(const ListQueue &other);
    ~ListQueue() throw(); // out of line, folded with the list's own destructor
                          // (e.g. 0x005744E0)
    T PopFront();
    // 0x004729A0 for the XML builders' state queues.
    T PopBack()
    {
        if (!this->empty())
        {
            T value = this->back();
            this->pop_back();
            return value;
        }
        return this->defaultValue;
    }
    // 0x00745230 (<unsigned int>): removes every element equal to *value; ret 4
    // (CProjectileManager::RemoveProjectile 0x00679B90,
    // TwoDimArrayCache::ReleaseReference 0x004E1210)
    void ListRemoveValue(const T *value);
    typedef typename ECBase::ECList<T>::Cursor Cursor;
    // 0x0079A190 (<int>, Core::DerefValidListIterator<int>): dereferences a valid
    // list cursor, else returns fallback.
    T *DerefValidListIterator(Cursor *cursor);
    // 0x00469870: points the cursor at the last element and returns it; on an
    // empty queue the cursor is marked invalid and the fallback is returned
    T *Top(Cursor *cursor);
    // 0x00649CF0 (<CAIEvent*>, ClientAIMaster::AddEventLater): inserts value
    // after a valid position, else appends; returns the new element's position
    Cursor InsertListElementAfter(const T &value, const Cursor &position);
    // 0x0080E2F0 (AnimationEvent *): AnimationManager::ClearEvents frees the events in one queue.
    void DeleteAll() throw();
    // 0x00749590 (<TwoDimArrayCache::Entry*>): destroys every entry through its virtual destructor, then clears the
    // list; ecx is TwoDimArrayCache::entryList (~TwoDimArrayCache 0x00749D10).
    void DeleteEntries();
    void ExecuteAndDeleteAll();   // 0x004D1F80
    unsigned int GetSize() const; // 0x007B51E0 (folded Stub::GetDword_0x8)
};

// 0x00698460: the front of a projectile queue (0xFFFFFFFF when empty), popped
template <> unsigned int ListQueue<unsigned int>::PopFront();

template <> void ListQueue<void *>::DeleteAll() throw();

// The constructor stores the fallback (0x004C5C60, one body for every pointer queue: the linker folds them).
template <class T>
ListQueue<T>::ListQueue(T fallback) : ECBase::ECList<T>(typename ECBase::ECList<T>::CopyFallback(), fallback)
{
}

template <class T> __declspec(noinline) ListQueue<T>::ListQueue(const ListQueue &other) : ECBase::ECList<T>(other)
{
}

template <class T> __declspec(noinline) ListQueue<T>::~ListQueue() throw()
{
}

template <class T> ListQueue<T> &ListQueue<T>::operator=(const ListQueue &other)
{
    ECBase::ECList<T>::operator=(other);
    return *this;
}

template <class T> void ListQueue<T>::DeleteAll() throw()
{
    for (iterator it = begin(); it != end(); ++it)
    {
        T value = *it;
        if (value)
            delete value;
    }
    clear();
}

template <class T> T ListQueue<T>::PopFront()
{
    if (!this->empty())
    {
        T value = this->std::list<T>::front();
        this->pop_front();
        return value;
    }
    return this->defaultValue;
}

// Out of line, its body visible to its callers (0x00745230: cmp [ecx+8],0, then
// jmp std::list::remove).
template <class T> void ListQueue<T>::ListRemoveValue(const T *value)
{
    if (!this->empty())
    {
        this->remove(*value);
    }
}

template <class T> __declspec(noinline) T *ListQueue<T>::DerefValidListIterator(Cursor *cursor)
{
    return cursor->second ? &*cursor->first : &this->defaultValue;
}

template <class T> __declspec(noinline) T *ListQueue<T>::Top(Cursor *cursor)
{
    if (this->empty())
    {
        cursor->second = false;
        return &this->defaultValue;
    }
    cursor->first = this->end();
    --cursor->first;
    cursor->second = true;
    return &*cursor->first;
}
} // namespace Core
