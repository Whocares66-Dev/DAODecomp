#include <map>

class AnimClip {
public:
    ~AnimClip();
};

typedef std::map<int, AnimClip*>::_Mybase ClipTree;
template<> void ClipTree::_Erase(_Nodeptr);
template<> __declspec(noinline) ClipTree::const_iterator&
ClipTree::const_iterator::operator++() {
    _Inc();
    return *this;
}

// TreeClipCache::gadByRow is a Map<int, AnimClip*> at +4, with
// a default value at Map+0x10 (DAOAddressLibrary's proven layout).
template<class K, class V>
class Map : public std::map<K, V> {
public:
    void clear();
    V defaultValue;
};

// Deletes the cached AnimClips, then clears the tree of row IDs.
// FUNCTION: 0x00A5E250
template<> void Map<int, AnimClip*>::clear()
{
    for (iterator it = begin(); it != end(); it._Inc()) {
        delete it->second;
    }
    std::map<int, AnimClip*>::clear();
}
