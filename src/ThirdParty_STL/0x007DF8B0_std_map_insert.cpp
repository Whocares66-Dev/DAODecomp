// best attempt, score 4 (0 = match), GPT-6.1 Terra (Codex): NAME: 0x004FE970 std::_Tree<std::_Tmap_traits<unsigned int,?>>::const_iterator::operator-- cannot be right because the actual VC8 STL header emits const_iterator::_Dec at this call; 0 bytes differ, score 4 from this sole reference mismatch.
#include <map>
struct Value { int data[4]; };
// FUNCTION: 0x007DF8B0 std::_Tree<std::_Tmap_traits<unsigned int,Value>>::insert
template class std::map<unsigned int, Value>;
template class std::_Tree<std::_Tmap_traits<unsigned int, Value, std::less<unsigned int>, std::allocator<std::pair<const unsigned int, Value> >, false> >;
