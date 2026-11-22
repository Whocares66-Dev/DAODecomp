#include <map>
#include <list>
#include "InputMapper/KeyWord.h"  // verified class header (tools/adopt.py)
namespace InputMapper {
    struct Entry;
    inline bool operator<(const KeyWord& left, const KeyWord& right) {
        return left.operator<(&right.word) != 0;
    }
}
template<class T> struct StatefulAllocator : std::allocator<T> {
    short state;
    StatefulAllocator() {} 
    template<class U> StatefulAllocator(const StatefulAllocator<U>&) {}
    template<class U> struct rebind { typedef StatefulAllocator<U> other; };
};
// Erases an iterator from the input mapping tree.
// FUNCTION: 0x0087C530 std::_Tree::erase
template class std::map<InputMapper::KeyWord, std::list<InputMapper::Entry*, StatefulAllocator<InputMapper::Entry*> > >;



