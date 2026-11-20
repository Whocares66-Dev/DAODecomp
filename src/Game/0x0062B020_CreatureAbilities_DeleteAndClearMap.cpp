#include <map>
#include <string>
template<> std::basic_string<wchar_t>::~basic_string();
class QuickslotEntry {
public:
    int unk0;
    std::wstring name;
};
typedef std::map<int, QuickslotEntry*> QuickslotMap;
typedef QuickslotMap::_Mybase Tree;
template<> void Tree::_Erase(_Nodeptr);
template<> __declspec(noinline) Tree::const_iterator& Tree::const_iterator::operator++() {
    _Inc();
    return *this;
}
class CreatureAbilities {
public:
    template<class K, class V> void DeleteAndClearMap();
};
// FUNCTION: 0x0062B020
template<> void CreatureAbilities::DeleteAndClearMap<int, QuickslotEntry*>() {
    QuickslotMap& entries = *(QuickslotMap*)this;
    for (QuickslotMap::iterator it = entries.begin(); it != entries.end(); ++it) {
        delete it->second;
    }
    entries.clear();
}
