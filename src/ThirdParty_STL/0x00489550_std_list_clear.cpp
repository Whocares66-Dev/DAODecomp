#include <list>
#include <string>
#include <utility>
template<> std::basic_string<wchar_t>::~basic_string();
template<> std::list<std::wstring>::~list();
// FUNCTION: 0x00489550 std::list::clear
template class std::list<std::pair<std::wstring, std::list<std::wstring> > >;
