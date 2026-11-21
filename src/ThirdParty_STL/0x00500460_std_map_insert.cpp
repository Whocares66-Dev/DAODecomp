// best attempt, score 4 (0 = match), GPT-6.1 Terra (Codex): Score 4, zero bytes differ; NAME: 0x004FE970 std::_Tree<std::_Tmap_traits<unsigned int,?>>::const_iterator::operator-- cannot be right because the unmodified VC8 std::map instantiation calls const_iterator::_Dec at this address, while all 185 instruction bytes match.
#include <map>
struct Value { int data[4]; };
// FUNCTION: 0x00500460 std::_Tree<std::_Tmap_traits<unsigned int,Value>>::insert
template class std::map<unsigned int, Value>;
template class std::_Tree<std::_Tmap_traits<unsigned int, Value, std::less<unsigned int>, std::allocator<std::pair<const unsigned int, Value> >, false> >;
