#pragma once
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
    struct Cursor : public std::pair<typename std::list<T>::iterator, bool>
    {
        Cursor();
    };
    void push_back(const T &value);
    void push_front(const T &value);
    void pop_front(); // 0x00698400 (<unsigned int>)

    ~ECList();
    // The list's head node (std::list::_Buynode, out of line), the fallback
    // element and the size, one COMDAT per T
    // (<ECInput::Event> 0x0087DAC0: thiscall, the 16-byte fallback by value, ret
    // 0x10; called by DeviceStates' constructor 0x0087DD00 with a default-built
    // Event).
    explicit ECList(T fallback = T());

  protected:
    struct CopyFallback
    {
    };
    __forceinline ECList(CopyFallback, const T &value) : defaultValue(value)
    {
    }

  public:
    unsigned int GetSize() const;      // 0x007B51E0 (folded Stub::GetDword_0x8)
    void Clear();                      // 0x00645A50 for DirectoryEntry, ECString and IniSectionEntry
    T &ValueOrDefault(Cursor *cursor); // 0x004CEEA0 for DirectoryEntry
    T *GetNext(Cursor *cursor);        // 0x00406030
    T *GetPrev(Cursor *cursor);        // 0x006AD400
    // Sets the cursor to the first position (0x004DF670; 0x005D7080 for ECFileAccess::DirectoryEntry).
    T *GetFirst(Cursor *cursor);
    T &front(); // 0x00697BF0 (<unsigned int>)
    using std::list<T>::erase;
    Cursor erase(Cursor *position); // 0x0062ABC0
    T *GetNext_0xC(Cursor *cursor); // 0x0071C190
    bool Contains(const T *value);  // 0x00538ED0
    // CAIEvent * and ECResMan::ResourceSource * share this body. Insert before
    // a valid position or append, then return the new element's position.
    Cursor Insert(const T &value, const Cursor &position); // 0x00649DB0

    T defaultValue; // the fallback element
};

// Keep the primary destructor out of line in callers that use the list
// directly.
template <class T> inline ECList<T>::~ECList()
{
}

template <class T> inline ECList<T>::ECList(T fallback) : defaultValue(fallback)
{
}

template <class T> ECList<T>::Cursor::Cursor()
{
}

template <class T> void ECList<T>::push_back(const T &value)
{
    std::list<T>::push_back(value);
}

template <class T> void ECList<T>::push_front(const T &value)
{
    std::list<T>::push_front(value);
}

template <class T> void ECList<T>::pop_front()
{
    std::list<T>::pop_front();
}

template <class T> unsigned int ECList<T>::GetSize() const
{
    return this->size();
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

template <class T> T *ECList<T>::GetFirst(Cursor *cursor)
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

template <class T> T *ECList<T>::GetNext_0xC(Cursor *cursor)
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

template <class T> T *ECList<T>::GetPrev(Cursor *cursor)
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

template <class T> typename ECList<T>::Cursor ECList<T>::erase(Cursor *position)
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

template <class T> typename ECList<T>::Cursor ECList<T>::Insert(const T &value, const Cursor &position)
{
    Cursor result;
    if (position.second)
    {
        result.first = this->insert(position.first, value);
    }
    else
    {
        this->push_back(value);
        result.first = this->end();
        --result.first;
    }
    result.second = true;
    return result;
}

template <class T> bool ECList<T>::Contains(const T *value)
{
    if (this->empty())
    {
        return false;
    }
    return std::find(this->begin(), this->end(), *value) != this->end();
}

} // namespace ECBase
