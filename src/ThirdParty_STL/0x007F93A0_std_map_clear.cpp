#include <map>

// SlotItemLocation::slots is Map<unsigned int, CCItem*> (structs.csv).
// Its caller at 0x007F535E passes SlotItemLocation+8 to this function.
// This is the owning Map wrapper; VC8 std::map::clear has no delete loop.
class CCItem {
public:
    virtual ~CCItem();
};

typedef std::map<unsigned int, CCItem*>::_Mybase ItemTree;
template<> void ItemTree::_Erase(_Nodeptr);
// Same VC8 helper definition proven by 0x0062B530 DeletingMap::DeleteAll.
template<> __declspec(noinline) ItemTree::const_iterator&
ItemTree::const_iterator::operator++()
{
    _Inc();
    return *this;
}

template<class K, class V>
class Map : public std::map<K, V> {
public:
    void clear();
    int unkC;
    V defaultValue;
};

// FUNCTION: 0x007F93A0 Map<unsigned int,CCItem*>::clear
template<> void Map<unsigned int, CCItem*>::clear()
{
    for (iterator it = begin(); it != end(); it._Inc()) {
        delete it->second;
    }
    std::map<unsigned int, CCItem*>::clear();
}

