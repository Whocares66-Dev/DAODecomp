#include <map>

namespace std {
template<class T> struct list {
    list(unsigned int n);
    list(const list& o);
    int pad[4];
};
}

class InputMapper {
public:
    struct Entry;
    struct KeyWord {
        KeyWord(const unsigned int* first, const unsigned int* second);
        unsigned int word;
        unsigned int state;
        bool operator<(const KeyWord& o) const { return word < o.word; }
    };
};

// FUNCTION: 0x0087B880 std::_Tree<std::_Tmap_traits<InputMapper::KeyWord,std::list<InputMapper::Entry*>>>::_Lrotate
template class std::_Tree<std::_Tmap_traits<InputMapper::KeyWord,std::list<InputMapper::Entry*>,std::less<InputMapper::KeyWord>,std::allocator<std::pair<const InputMapper::KeyWord,std::list<InputMapper::Entry*> > >,false > >;
