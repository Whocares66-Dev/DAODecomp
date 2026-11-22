#include <list>
#include <map>
#include "InputMapper/KeyWord.h"  // verified class header (tools/adopt.py)
namespace InputMapper {
struct Entry;
__forceinline bool operator<(const KeyWord& left, const KeyWord& right) {
    return static_cast<unsigned char>(left.operator<(&right.word)) != 0;
}
}
template<class T> struct StatefulAllocator : std::allocator<T> {
    short state;
    StatefulAllocator() {}
    template<class U> StatefulAllocator(const StatefulAllocator<U>&) {}
    template<class U> struct rebind { typedef StatefulAllocator<U> other; };
};
// FUNCTION: 0x0087B840 std::_Tree<std::_Tmap_traits<InputMapper::KeyWord,std::list<InputMapper::Entry *,std::allocator<InputMapper::Entry *> >,std::less<InputMapper::KeyWord>,std::allocator<std::pair<InputMapper::KeyWord const ,std::list<InputMapper::Entry *,std::allocator<InputMapper::Entry *> > > >,0> >::_Lbound
template class std::map<InputMapper::KeyWord, std::list<InputMapper::Entry*, StatefulAllocator<InputMapper::Entry*> > >;
