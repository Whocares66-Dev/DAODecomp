#include <map>
#include <string>
template<> std::basic_string<wchar_t>::~basic_string();
typedef std::map<std::wstring,std::wstring>::_Mybase Tree;
typedef std::pair<Tree,std::wstring> Pair;
void destroy(Pair* p) { p->~Pair(); }
// FUNCTION: 0x00461370 std::pair<std::_Tree,std::basic_string>::~pair
template std::pair<Tree,std::wstring>::~pair();
