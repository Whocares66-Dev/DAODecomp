#include <map>
#include <string>
typedef std::_Tree<std::_Tmap_traits<std::wstring, unsigned int, std::less<std::wstring>, std::allocator<std::pair<const std::wstring, unsigned int> >, false> > Tree;
typedef std::pair<const std::wstring, unsigned int> Value;
// FUNCTION: 0x00513F70 std::_Tree<std::basic_string<wchar_t>,unsigned int>::insert
template std::pair<Tree::iterator, bool> Tree::insert(const Value&);
