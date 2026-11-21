// best attempt, score 4 (0 = match), GPT-6.1 Terra (Codex): NAME: 0x004E6E50 std::_Tree<?>::const_iterator::operator++ cannot be right because the byte-identical VC8 std::map insert calls const_iterator::_Dec when decrementing the insertion iterator; score 4, zero byte differences, sole reference mismatch at +0x80.
#include <map>
struct Value { int data[7]; };
// FUNCTION: 0x00881AE0 std::_Tree<std::_Tmap_traits<unsigned int,Value>>::insert
template class std::map<unsigned int, Value>;
template class std::_Tree<std::_Tmap_traits<unsigned int,Value,std::less<unsigned int>,std::allocator<std::pair<const unsigned int,Value> >,false> >;
