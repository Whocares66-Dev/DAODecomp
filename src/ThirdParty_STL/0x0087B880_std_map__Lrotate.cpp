#include <map>
#include "InputMapper/KeyWord.h"  // verified class header (tools/adopt.py)

namespace std {
template<class T> struct list {
    list(unsigned int n);
    list(const list& o);
    int pad[4];
};
}

namespace InputMapper {
struct Entry;
inline bool operator<(const KeyWord& lhs, const KeyWord& rhs) {
    return lhs.word < rhs.word;
}
}

// FUNCTION: 0x0087B880 std::_Tree<std::_Tmap_traits<InputMapper::KeyWord,std::list<InputMapper::Entry*>>>::_Lrotate
template class std::_Tree<std::_Tmap_traits<InputMapper::KeyWord,std::list<InputMapper::Entry*>,std::less<InputMapper::KeyWord>,std::allocator<std::pair<const InputMapper::KeyWord,std::list<InputMapper::Entry*> > >,false > >;
