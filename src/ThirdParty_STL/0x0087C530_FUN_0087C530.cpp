#include <map>
#include <list>
class InputMapper {
public:
    struct Entry;
    struct KeyWord {
        unsigned int word;
        unsigned int state;
        bool operator<(const KeyWord& o) const { return word < o.word; }
    };
};
template<class T> struct StatefulAllocator : std::allocator<T> {
    short state;
    StatefulAllocator() {} 
    template<class U> StatefulAllocator(const StatefulAllocator<U>&) {}
    template<class U> struct rebind { typedef StatefulAllocator<U> other; };
};
// Erases an iterator from the input mapping tree.
// FUNCTION: 0x0087C530 std::_Tree::erase
template class std::map<InputMapper::KeyWord, std::list<InputMapper::Entry*, StatefulAllocator<InputMapper::Entry*> > >;



