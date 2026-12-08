#pragma once
// The engine's set with a default value, the address library's DefaultSet<T>
// (constructor 0x0052A8D0, destructor 0x0052A980, Begin 0x006AD480, Next
// 0x006AD4D0): a std::set<T> at +0 and, at +0xC, the default value on the heap.
// - constructor (ret 4; 0x00515030 for GUI::ScaleformManager's <GuiMovie*>,
// named std::set<void*>::set upstream): the
//   empty tree (_Buynode, nil byte, head linked to itself, size 0), then `new
//   T(defaultValue)`, the argument taken by value;
// - destructor (0x00827A30 for <GuiMovie*>, named std::list<T>::~list
// upstream): the default deleted first, then the
//   tree (erase(begin, end), the head freed);
// - Begin / Next, out of line: they walk a std::pair<const_iterator, bool>
// (GUI::ScaleformManager::SetRunning
//   0x005118C0 builds it with the pair's constructor, then loops while the flag
//   is set).
#include <set>

template <class T, class Pr = std::less<T> > class DefaultSet
{
  public:
    typedef std::multiset<T, Pr> Set;
    typedef std::pair<typename Set::const_iterator, bool> Iterator;
    typedef std::pair<typename Set::iterator, bool> MutableIterator;
    // Out of line in the exe (each owner calls them); defined per instantiation
    // in the file the exe places them in: `DefaultSet(T defaultValue) :
    // defaultValue(new T(defaultValue)) {}` and `~DefaultSet() { delete
    // defaultValue; }`.
    explicit DefaultSet(T defaultValue);
    ~DefaultSet();
    DefaultSet &operator=(const DefaultSet &other);
    const T &Begin(Iterator &i);
    const T &Begin(MutableIterator &i);
    template <class Cursor> __forceinline const T &BeginCursor(Cursor &i);
    const T &Next(Iterator &i);
    const T &Next(MutableIterator &i);
    template <class Cursor> __forceinline const T &NextCursor(Cursor &i);
    // thiscall, out of line (the library names them for <unsigned int>; they were
    // filed under a second name, ECSet, until 2026-11-25): Insert passes the
    // value to the tree's insert 0x00870710 and drops the returned pair (ret 4)
    bool Contains(const T *key);                // 0x008704D0 (<unsigned int>)
    void Insert(const T *value);                // 0x00870780 (<unsigned int>)
    Iterator Find(const T &key);                // 0x00823190 (<Physics::PhysicsActor*>)
    Iterator Erase(Iterator &it);               // 0x00824B30 (<Physics::PhysicsActor*>)
    MutableIterator Erase(MutableIterator &it); // 0x006AFF70 (<int>)
    Set set;                                    // +0x00
    T *defaultValue;                            // +0x0C
};

// Begin 0x006AD480 / Next 0x006AD4D0 (one body each for every 4-byte T):
// defined here, out of class and not inline, so they stay out-of-line calls but
// their bodies are visible to callers. A caller's iterator pair whose address
// goes to them then does not escape, and its words are read when needed and
// kept in registers (FetchResults 0x00822E20; dev/2026-11-24-pattern-RI.md).
template <class T, class Pr> template <class Cursor> __forceinline const T &DefaultSet<T, Pr>::BeginCursor(Cursor &i)
{
    if (set.empty())
    {
        i.second = false;
        return *defaultValue;
    }
    i.first = set.begin();
    i.second = true;
    return *i.first;
}

template <class T, class Pr> template <class Cursor> __forceinline const T &DefaultSet<T, Pr>::NextCursor(Cursor &i)
{
    if (i.second)
    {
        ++i.first;
        if (i.first == set.end())
        {
            i.second = false;
        }
        else
        {
            return *i.first;
        }
    }
    return *defaultValue;
}

template <class T, class Pr> const T &DefaultSet<T, Pr>::Begin(Iterator &i)
{
    return BeginCursor(i);
}

template <class T, class Pr> const T &DefaultSet<T, Pr>::Begin(MutableIterator &i)
{
    return BeginCursor(i);
}

template <class T, class Pr> const T &DefaultSet<T, Pr>::Next(Iterator &i)
{
    return NextCursor(i);
}

template <class T, class Pr> const T &DefaultSet<T, Pr>::Next(MutableIterator &i)
{
    return NextCursor(i);
}
