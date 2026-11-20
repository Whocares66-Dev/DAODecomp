#pragma inline_depth(6)
#include <map>
#include <string>
struct Value { std::wstring text; };
// FUNCTION: 0x00881050 std::_Tree<std::_Tmap_traits<int,Value,std::less<int>,std::allocator<std::pair<int const ,Value> >,0> >::_Erase
template class std::map<int, Value>;
