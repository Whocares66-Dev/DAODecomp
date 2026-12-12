#pragma once
#define DAO_ECLIST_DEFINED
#include <algorithm>
#include <list>
#include <utility>

namespace ECBase
{
// The engine list: a VC8 std::list (0xC bytes: allocator, head, size) followed
// by a fallback element that the cursor accessors return when they run off the
// end (GetPrev 0x006AD400 returns this+0xC for a list of pointers).
template <class T> class ECList : public std::list<T>
{
  public:
    // A position in the list and whether it is valid.
    typedef std::pair<typename std::list<T>::iterator, bool> Cursor;

    __forceinline ECList()
    {
    }
    ~ECList();
    // The list's head node (std::list::_Buynode, out of line), the fallback
    // element and the size, one COMDAT per T
    // (<ECInput::Event> 0x0087DAC0: thiscall, the 16-byte fallback by value, ret
    // 0x10; called by DeviceStates' constructor 0x0087DD00 with a default-built
    // Event). Defined in the file the exe places it in.
    explicit ECList(T fallback);

  protected:
    struct CopyFallback
    {
    };
    __forceinline ECList(CopyFallback, const T &value) : defaultValue(value)
    {
    }

  public:
    void Clear();                // 0x00645A50 for DirectoryEntry, ECString and IniSectionEntry
    T *GetNext(Cursor *cursor);  // 0x00406030
    T *GetPrev(Cursor *cursor);  // 0x006AD400
    T *GetFirst(Cursor *cursor); // 0x004DF670 (folded: Stub::ListFrontOrDefault)
    T &front();                  // 0x00697BF0 (<unsigned int>)
    // 0x005D7080 (ECList<ECFileAccess::DirectoryEntry>; the library names it
    // ECList<?>::front): the first position, as GetFirst
    __declspec(noinline) T *front(Cursor *cursor)
    {
        if (this->empty())
        {
            cursor->second = false;
            return &this->defaultValue;
        }
        cursor->first = this->begin();
        cursor->second = true;
        return &*cursor->first;
    }
    // 0x0062ABC0 (ret 8): constructs a Cursor in the raw storage at out
    // (std::pair's constructor, 0x005389F0), erases the position's element
    // (std::list::erase), stores the following position in *out and clears the
    // position's valid flag; returns out (valid when the new position is not
    // end()).
    using std::list<T>::erase;
    Cursor *erase(void *out, Cursor *position);
    Cursor erase(Cursor *position); // 0x0062ABC0
    T *GetNext_0xC(Cursor *cursor); // 0x0071C190
    bool Contains(void *value);     // 0x00538ED0
    // 0x00649DB0 (<CAIEvent*>, ret 0xC): inserts value before a valid position,
    // else appends; returns the new element's position (valid) through the hidden
    // result.
    Cursor Insert(const T &value, const Cursor &position); // 0x00649DB0
    // The same function, its hidden result written as a parameter (as erase above): ResMan::AddSource 0x004C7EA0
    // passes its own scan cursor as the result.
    Cursor *Insert(void *out, const T &value, const Cursor &position);

    T defaultValue; // the fallback element
};

// Keep the primary destructor out of line in callers that use the list
// directly.
template <class T> inline ECList<T>::~ECList()
{
}

template <class T> void ECList<T>::Clear()
{
    std::list<T>::clear();
}

template <class T> inline T *ECList<T>::GetNext(Cursor *cursor)
{
    if (cursor->second)
    {
        ++cursor->first;
        if (cursor->first == this->end())
        {
            cursor->second = false;
        }
        else
        {
            return &*cursor->first;
        }
    }
    return &this->defaultValue;
}

template <class T> __declspec(noinline) T *ECList<T>::GetFirst(Cursor *cursor)
{
    if (this->empty())
    {
        cursor->second = false;
        return &this->defaultValue;
    }
    cursor->first = this->begin();
    cursor->second = true;
    return &*cursor->first;
}

template <class T> __declspec(noinline) T *ECList<T>::GetNext_0xC(Cursor *cursor)
{
    if (cursor->second)
    {
        ++cursor->first;
        if (cursor->first == this->end())
        {
            cursor->second = false;
        }
        else
        {
            return &*cursor->first;
        }
    }
    return &this->defaultValue;
}

template <class T> __declspec(noinline) T *ECList<T>::GetPrev(Cursor *cursor)
{
    if (cursor->second)
    {
        if (cursor->first == this->begin())
        {
            cursor->second = false;
        }
        else
        {
            return &*--cursor->first;
        }
    }
    return &this->defaultValue;
}

template <class T> __declspec(noinline) typename ECList<T>::Cursor ECList<T>::erase(Cursor *position)
{
    Cursor result;
    if (position->second)
    {
        position->second = false;
        result.first = std::list<T>::erase(position->first);
        if (result.first != this->end())
        {
            result.second = true;
        }
    }
    return result;
}

template <class T> __declspec(noinline) typename ECList<T>::Cursor *ECList<T>::erase(void *out, Cursor *position)
{
    Cursor erased = erase(position);
    Cursor *result = static_cast<Cursor *>(out);
    *result = erased;
    return result == position ? position : result;
}

template <class T> __declspec(noinline) bool ECList<T>::Contains(void *value)
{
    if (this->empty())
    {
        return false;
    }
    return std::find(this->begin(), this->end(), *static_cast<const T *>(value)) != this->end();
}

} // namespace ECBase
