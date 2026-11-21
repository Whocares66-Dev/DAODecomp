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
template<> __declspec(noinline) void Tree::const_iterator::_Inc() {
    _SCL_SECURE_VALIDATE(this->_Mycont != NULL);
    if (_Isnil(_Ptr)) { _SCL_SECURE_OUT_OF_RANGE; }
    else if (!_Isnil(_Right(_Ptr))) _Ptr = _Min(_Right(_Ptr));
    else {
        _Nodeptr p;
        while (!_Isnil(p = _Parent(_Ptr)) && _Ptr == _Right(p)) _Ptr = p;
        _Ptr = p;
    }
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



