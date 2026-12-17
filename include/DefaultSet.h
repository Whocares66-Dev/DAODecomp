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
// - Begin / Next, out of line: they walk a position and a valid flag, either the
//   set's Cursor (its constructor 0x005389F0 is out of line: SetRunning 0x005118C0,
//   CCCreature::UpdatePerception 0x006B89B0, Find, Erase) or a plain
//   std::pair<const_iterator, bool> (constructed in place: FindMovie 0x00511730,
//   CCCreature::IsPerceivingHostiles 0x006AC230).
#include <set>

template <class T, class Pr = std::less<T> > class DefaultSet
{
  public:
    typedef std::multiset<T, Pr> Set;
    typedef std::pair<typename Set::const_iterator, bool> Iterator;
    typedef std::pair<typename Set::iterator, bool> MutableIterator;
    // The set's cursor: its constructor is defined below the class, so every
    // user calls it (0x005389F0, one body with the engine list's cursor).
    struct Cursor : public MutableIterator
    {
        Cursor();
    };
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
    bool Contains(const T *key);       // 0x008704D0 (<unsigned int>)
    void Insert(const T &value);       // 0x00870780 (<unsigned int>)
    Cursor Find(const T &key);         // 0x00823190 (<Physics::PhysicsActor*>)
    Cursor Erase(MutableIterator &it); // 0x00824B30 (<Physics::PhysicsActor*>), 0x006AFF70 (<unsigned long>)
    // DefaultSetOps.h also defines DeleteAll (0x00512000 for <GuiMovie *, LayerLess>) and
    // the predicate overload of Find (0x00512100). The <GuiMovieEntry> specialization
    // in IGraphicsInternal.cpp constructs its own predicate from a movie view.
    void DeleteAll();
    void Clear();
    template <class Key> Cursor Find(Key key);
    Set set;         // +0x00
    T *defaultValue; // +0x0C
};

template <class T, class Pr> DefaultSet<T, Pr>::Cursor::Cursor()
{
}

template <class T, class Pr> void DefaultSet<T, Pr>::Clear()
{
    set.clear();
}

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
