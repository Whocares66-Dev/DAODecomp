#include "std/_Tree/const_iterator.h"
namespace Console {
class ConsoleFunc {
public:
    virtual void vfunction0();
    virtual void vfunction1();
    virtual ~ConsoleFunc();
};
}
typedef std::map<std::wstring, Console::ConsoleFunc*> ConsoleFuncMap;
typedef ConsoleFuncMap::_Mybase Tree;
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
namespace Console {
class Console {
public:
    template<class K, class V> void DeleteAndClearMap();
};
}
// FUNCTION: 0x00841FD0
template<> void Console::Console::DeleteAndClearMap<std::wstring, Console::ConsoleFunc*>() {
    ConsoleFuncMap& entries = *(ConsoleFuncMap*)this;
    for (ConsoleFuncMap::iterator it = entries.begin(); it != entries.end(); ++it) {
        delete it->second;
    }
    entries.clear();
}
