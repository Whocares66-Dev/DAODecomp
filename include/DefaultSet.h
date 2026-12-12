#pragma once
// The engine's set with a default value, the address library's DefaultSet<T>
// (constructor 0x0052A8D0, destructor 0x0052A980, Begin 0x006AD480, Next
// 0x006AD4D0) stores a std::multiset<T, Pr> at +0 and a pointer to the heap-allocated default value at +0xC.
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
    // Out of line in the exe (each owner calls them). Insert and the
    // constructor are defined below, so each user's object instantiates them
    // (CCCreature's emits 0x006B1120). The destructor is in DefaultSetOps.h. It, operator=
    // and Contains are visible to selected users (PhysicsScene's emits the destructor
    // 0x00827A30): CCCreature::FindPerceptionNewcomers 0x006B8540 calls
    // Contains with its body hidden (the id's address escapes), and a visible
    // destructor or operator= can change which erase(first, last) the linker
    // selects. At 0x00600440 clear is inlined, even though CCParty::UpdateSurvival
    // calls the out-of-line copy at 0x006318E0.
    explicit DefaultSet(T defaultValue);
    ~DefaultSet();
    DefaultSet &operator=(const DefaultSet &other);
    const T &Begin(Iterator &i);
    const T &Begin(MutableIterator &i);
    const T &Next(Iterator &i);
    const T &Next(MutableIterator &i);
    // thiscall, out of line (the library names them for <unsigned int>; they were
    // filed under a second name, ECSet, until 2026-11-25): Insert passes the
    // value to the tree's insert 0x00870710 and drops the returned pair (ret 4);
    // it takes a reference (IGraphicsInternal::AddGuiMovie 0x0052B490 passes a
    // temporary GuiMovieEntry and destroys it after the call)
    bool Contains(const T *key);                // 0x008704D0 (<unsigned int>)
    void Insert(const T &value);                // 0x00870780 (<unsigned int>)
    Iterator Find(const T &key);                // 0x00823190 (<Physics::PhysicsActor*>)
    Iterator Erase(Iterator &it);               // 0x00824B30 (<Physics::PhysicsActor*>)
    MutableIterator Erase(MutableIterator &it); // 0x006AFF70 (<unsigned long>)
    // Written per element type in the owner's unit, where the exe has them among
    // its ordinary functions: DeleteAll deletes every element, then empties the
    // set (0x00512000, <GuiMovie *, LayerLess>); Find(key) is the first element
    // that the element type's matcher built from the key accepts, by
    // std::find_if, with the key by value (a movie's GPtr<GFxMovieView>:
    // 0x00512100 for <GuiMovie *, LayerLess>, 0x00528A30 for <GuiMovieEntry>,
    // the same bytes and one unwind table).
    void DeleteAll();
    template <class Key> Iterator Find(Key key);
    Set set;         // +0x00
    T *defaultValue; // +0x0C
};

template <class T, class Pr> DefaultSet<T, Pr>::DefaultSet(T defaultValue) : defaultValue(new T(defaultValue))
{
}

template <class T, class Pr> void DefaultSet<T, Pr>::Insert(const T &value)
{
    set.insert(value);
}

// Begin 0x006AD480 / Next 0x006AD4D0 (one body each for every 4-byte T):
// defined here, out of class and not inline, so they stay out-of-line calls but
// their bodies are visible to callers. A caller's iterator pair whose address
// goes to them then does not escape, and its words are read when needed and
// kept in registers (FetchResults 0x00822E20; dev/2026-11-24-pattern-RI.md).
template <class T, class Pr> const T &DefaultSet<T, Pr>::Begin(Iterator &i)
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

template <class T, class Pr> const T &DefaultSet<T, Pr>::Begin(MutableIterator &i)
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

template <class T, class Pr> const T &DefaultSet<T, Pr>::Next(Iterator &i)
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

template <class T, class Pr> const T &DefaultSet<T, Pr>::Next(MutableIterator &i)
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
