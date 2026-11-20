#include <list>
#include <map>
namespace InputMapper {
struct Entry;
struct KeyWord {
    unsigned int word, state, extra;
    bool operator<(const KeyWord& other) const;
};
}
// FUNCTION: 0x0087B840 std::_Tree<std::_Tmap_traits<InputMapper::KeyWord,std::list<InputMapper::Entry *,std::allocator<InputMapper::Entry *> >,std::less<InputMapper::KeyWord>,std::allocator<std::pair<InputMapper::KeyWord const ,std::list<InputMapper::Entry *,std::allocator<InputMapper::Entry *> > > >,0> >::_Lbound
template class std::map<InputMapper::KeyWord, std::list<InputMapper::Entry*> >;
