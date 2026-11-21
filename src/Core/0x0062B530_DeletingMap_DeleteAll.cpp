#include <map>
class MappedValue {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual ~MappedValue();
};
typedef std::map<int, MappedValue*>::_Mybase Tree;
template<> void Tree::_Erase(_Nodeptr);
template<> __declspec(noinline) Tree::const_iterator& Tree::const_iterator::operator++() {
    _Inc();
    return *this;
}
class DeletingMap : public std::map<int, MappedValue*> {
public:
    void DeleteAll();
};
// FUNCTION: 0x0062B530
void DeletingMap::DeleteAll()
{
    for (iterator it = begin(); it != end(); it._Inc()) {
        delete it->second;
    }
    clear();
}
