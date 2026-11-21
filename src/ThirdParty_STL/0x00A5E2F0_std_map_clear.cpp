#include <map>

class ClipEventsEntry {
public:
    ~ClipEventsEntry();
};

typedef std::map<int, ClipEventsEntry*>::_Mybase ClipTree;
template<> void ClipTree::_Erase(_Nodeptr);
template<> __declspec(noinline) ClipTree::const_iterator&
ClipTree::const_iterator::operator++() {
    _Inc();
    return *this;
}

// TreeClipCache::gadByRow is a Map<int, ClipEventsEntry*> at +4, with
// a default value at Map+0x10 (DAOAddressLibrary's proven layout).
template<class K, class V>
class Map : public std::map<K, V> {
public:
    void clear();
    V defaultValue;
};

// Deletes the cached ClipEventsEntrys, then clears the tree of row IDs.
// FUNCTION: 0x00A5E2F0
template<> void Map<int, ClipEventsEntry*>::clear()
{
    for (iterator it = begin(); it != end(); ++it) {
        delete it->second;
    }
    std::map<int, ClipEventsEntry*>::clear();
}
