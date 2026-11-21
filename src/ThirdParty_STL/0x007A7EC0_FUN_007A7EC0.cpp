// best attempt, score 4 (0 = match), GPT-6.1 Terra (Codex): Score 4: all 201 bytes match, but reference at +0x9a fails name check. NAME: 0x007A2330 std::_Tree_const_iterator<?>::_Inc cannot be right because the original VC8 STL headers define and emit std::_Tree<...>::const_iterator::_Inc; the same VC8 instantiation matches the complete function byte-for-byte.
#include <map>
struct Value { int a, b; };
// FUNCTION: 0x007A7EC0 std::_Tree<std::_Tmap_traits<int,Value>>::erase
template class std::map<int, Value>; template class std::_Tree<std::_Tmap_traits<int,Value,std::less<int>,std::allocator<std::pair<const int,Value> >,false> >;
