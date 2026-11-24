#pragma once
// The engine's set with a default value, the address library's DefaultSet<T> (constructor 0x0052A8D0, destructor
// 0x0052A980, Begin 0x006AD480, Next 0x006AD4D0): a std::set<T> at +0 and, at +0xC, the default value on the heap.
// - constructor (ret 4; 0x00515030 for GUI::ScaleformManager's <GuiMovie*>, named std::set<void*>::set upstream): the
//   empty tree (_Buynode, nil byte, head linked to itself, size 0), then `new T(defaultValue)`, the argument taken by
//   value;
// - destructor (0x00827A30 for <GuiMovie*>, named std::list<T>::~list upstream): the default deleted first, then the
//   tree (erase(begin, end), the head freed);
// - Begin / Next, out of line: they walk a std::pair<const_iterator, bool> (GUI::ScaleformManager::SetRunning
//   0x005118C0 builds it with the pair's constructor, then loops while the flag is set).
#include <set>

template<class T>
class DefaultSet {
public:
    typedef std::set<T> Set;
    typedef std::pair<typename Set::const_iterator, bool> Iterator;
    // Out of line in the exe (each owner calls them); defined per instantiation in the file the exe places them in:
    // `DefaultSet(T defaultValue) : defaultValue(new T(defaultValue)) {}` and `~DefaultSet() { delete defaultValue; }`.
    explicit DefaultSet(T defaultValue);
    ~DefaultSet();
    void Begin(Iterator& i);
    void Next(Iterator& i);
    Set set;          // +0x00
    T* defaultValue;  // +0x0C
};
