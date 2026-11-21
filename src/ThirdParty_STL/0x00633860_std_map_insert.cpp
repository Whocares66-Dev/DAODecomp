// best attempt, score 4 (0 = match), GPT-6.1 Terra (Codex): Score 4, zero bytes differ; real VC8 std::map<unsigned int, Value> with 12-byte Value produces a call to const_iterator::_Dec at +0x80. NAME: 0x00875360 std::_Tree<?>::const_iterator::operator-- cannot be right because the real VC8 STL instantiation calls const_iterator::_Dec at this address; renaming the compiler header helper would falsify the declaration.
#include <map>
struct Value { int a, b, c; };
// FUNCTION: 0x00633860 std::_Tree<std::_Tmap_traits<unsigned int,Value>>::insert
template class std::map<unsigned int, Value>;
template class std::_Tree<std::_Tmap_traits<unsigned int,Value,std::less<unsigned int>,std::allocator<std::pair<const unsigned int,Value> >,false> >;
