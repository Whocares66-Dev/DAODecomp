// best attempt, score 4 (0 = match), GPT-6.1 Terra (Codex): NAME: 0x007FB1D0 std::_Tree::_Copy_node cannot be right because the VC8 std::_Tree implementation emits the called two-argument node-copy overload as std::_Tree::_Copy; all 117 bytes match, but the checker rejects that reference.
#include <map>
// FUNCTION: 0x007FB290 std::_Tree<std::_Tmap_traits<int,int>>::_Copy
template class std::_Tree<std::_Tmap_traits<int,int,std::less<int>,std::allocator<std::pair<const int,int> >,false> >;
