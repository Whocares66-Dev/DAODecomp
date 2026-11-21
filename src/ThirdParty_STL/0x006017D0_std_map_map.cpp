// best attempt, score 4 (0 = match), GPT-6.1 Terra (Codex): Score 4, zero bytes differ; reference at +0x31 differs in name. NAME: 0x005FE920 std::_Tree<?>::_Buyheadnode cannot be right because the actual VC8 std::_Tree header names the called function _Buynode; explicit real template instantiation produces the exact bytes. First annotation used wstring and was not found; basic_string<wchar_t> selected the matching constructor.
#include <map>
#include <string>
// FUNCTION: 0x006017D0 std::_Tree<std::_Tmap_traits<int,std::basic_string<wchar_t>>>::_Tree
template class std::_Tree<std::_Tmap_traits<int,std::wstring,std::less<int>,std::allocator<std::pair<const int,std::wstring> >,false> >;
