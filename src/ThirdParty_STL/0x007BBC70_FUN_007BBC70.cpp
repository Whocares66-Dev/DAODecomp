// best attempt, score 4 (0 = match), GPT-6.1 Terra (Codex): NAME: 0x007A2330 std::_Tree_const_iterator<?>::_Inc cannot be right because the exact VC8 STL header instantiation produces std::_Tree<>::const_iterator::_Inc and all 201 bytes match; score 4 solely from this reference name.
#include <vector>
#include <list>
#include <map>
#include <set>
#include <deque>
#include <string>
#include <algorithm>
#include <memory>
#include <utility>
#include <hash_map>

// FUNCTION: 0x007BBC70 std::_Tree<std::_Tmap_traits<std::basic_string<wchar_t>,std::basic_string<wchar_t>>>::erase
template class std::map<std::wstring,std::wstring >; template class std::_Tree<std::_Tmap_traits<std::wstring,std::wstring,std::less<std::wstring >,std::allocator<std::pair<const std::wstring,std::wstring > >,false > >;
