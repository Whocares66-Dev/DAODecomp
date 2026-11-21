#include <map>

class AreaGridEntry {
public:
    ~AreaGridEntry();
};

typedef std::map<int, AreaGridEntry*>::_Mybase ClipTree;
template<> void ClipTree::_Erase(_Nodeptr);
template<> __declspec(noinline) ClipTree::const_iterator&
ClipTree::const_iterator::operator++() {
    _Inc();
    return *this;
}

// TreeClipCache::gadByRow is a Map<int, AreaGridEntry*> at +4, with
// a default value at Map+0x10 (DAOAddressLibrary's proven layout).
template<class K, class V>
class Map : public std::map<K, V> {
public:
    void clear();
    V defaultValue;
};

// Deletes the cached AreaGridEntrys, then clears the tree of row IDs.
// FUNCTION: 0x00A48600
template<> void Map<int, AreaGridEntry*>::clear()
{
    for (iterator it = begin(); it != end(); ++it) {
        delete it->second;
    }
    std::map<int, AreaGridEntry*>::clear();
}
