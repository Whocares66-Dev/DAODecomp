#include <map>
#include <list>
class InputMapper {
public:
    struct Entry;
    struct KeyWord {
        unsigned int word, state;
        bool operator<(const KeyWord& other) const;
    };
};

// The surrounding list is outside VC8's 12-byte std::map.
// Map is the engine wrapper shown by the packet's matching destructor shape.
template<class K, class V> class Map : public std::map<K, V> {
    int unkC, unk10;
    V defaultValue;
public:
    ~Map();
};
template<class K, class V> Map<K,V>::~Map() {}
// FUNCTION: 0x0087D050 Map<InputMapper::KeyWord,std::list<InputMapper::Entry*> >::~Map
template class Map<InputMapper::KeyWord,std::list<InputMapper::Entry*> >;
