#include <map>
#include <string>
typedef std::map<std::wstring,unsigned int> Map;
typedef std::_Tree<std::_Tmap_traits<std::wstring,unsigned int,std::less<std::wstring>,std::allocator<std::pair<const std::wstring,unsigned int> >,false> > Tree;
// FUNCTION: 0x00513DC0 std::_Tree<std::_Tmap_traits<std::basic_string<wchar_t>,unsigned int>>::insert
std::pair<Tree::iterator,bool> (Tree::*insertPtr)(const Tree::value_type&) = &Tree::insert;
