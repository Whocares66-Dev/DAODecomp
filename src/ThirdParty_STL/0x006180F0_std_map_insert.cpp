// best attempt, score 4 (0 = match), GPT-6.1 Terra (Codex): NAME: 0x004FE970 std::_Tree<std::_Tmap_traits<unsigned int,?>>::const_iterator::operator-- cannot be right because the real VC8 STL instantiation emits a call to const_iterator::_Dec at that address; the target function matches all 185 bytes, with this one name reference mismatch.
#include <map>
struct Value { int data[4]; };
// FUNCTION: 0x006180F0 std::_Tree<std::_Tmap_traits<unsigned int,Value>>::insert
template class std::map<unsigned int, Value>;
template class std::_Tree<std::_Tmap_traits<unsigned int,Value,std::less<unsigned int>,std::allocator<std::pair<const unsigned int,Value> >,false> >;
