// best attempt, score 4 (0 = match), GPT-6.1 Terra (Codex): Score 4, zero bytes differ; reference at +0x31 differs. NAME: 0x005FE920 std::_Tree<?>::_Buyheadnode cannot be right because the genuine VC8 std::_Tree copy constructor calls std::_Tree<>::_Buynode at that address; explicit instantiation produces identical 124 bytes.
#include <map>
#include <string>
typedef std::map<std::wstring, bool> Map;
// FUNCTION: 0x0088F6C0 std::_Tree<std::_Tmap_traits<std::basic_string<wchar_t>,bool>>::_Tree
template class std::_Tree<std::_Tmap_traits<std::wstring,bool,std::less<std::wstring>,std::allocator<std::pair<const std::wstring,bool> >,false> >;
Map *copyMap(const Map &m) { return new Map(m); }
