// best attempt, score 4 (0 = match), GPT-6.1 Terra (Codex): NAME: 0x004F2620 std::_Tree_const_iterator<?>::operator-- cannot be right because the actual VC8 map header emits std::_Tree<>::const_iterator::_Dec at this call; 0 bytes differ and the only reference error is this name.
#include <map>
struct Value { int a, b; };
// FUNCTION: 0x007BD7F0 std::_Tree<std::_Tmap_traits<unsigned int,Value>>::insert
template class std::map<unsigned int, Value>;
template class std::_Tree<std::_Tmap_traits<unsigned int,Value,std::less<unsigned int>,std::allocator<std::pair<const unsigned int,Value> >,false> >;
