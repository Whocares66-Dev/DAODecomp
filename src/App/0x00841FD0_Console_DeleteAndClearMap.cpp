#include <map>
#include <string>
namespace Console {
class ConsoleFunc {
public:
    virtual void vfunction0();
    virtual void vfunction1();
    virtual ~ConsoleFunc();
};
}
typedef std::map<std::wstring, Console::ConsoleFunc*>::_Mybase Tree;
template<> void Tree::_Erase(_Nodeptr);
template<> __declspec(noinline) Tree::const_iterator& Tree::const_iterator::operator++() {
    _Inc();
    return *this;
}
namespace Console {
class Console : public std::map<std::wstring, ConsoleFunc*> {
public:
    void DeleteAndClearMap();
};
}
// FUNCTION: 0x00841FD0
void Console::Console::DeleteAndClearMap()
{
    for (iterator it = begin(); it != end(); ++it) {
        delete it->second;
    }
    clear();
}
