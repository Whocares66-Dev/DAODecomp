// best attempt, score 4 (0 = match), GPT-6.1 Terra (Codex): NAME: 0x005FFC90 std::_Tree<?>::_Copy_node cannot be right because the VC8 SP1 xtree header names the two-node recursive overload _Copy; explicit instantiation produces 0 byte differences and this sole reference-name mismatch.
#include <map>
struct V { int d[7]; };
typedef std::_Tmap_traits<int, V, std::less<int>, std::allocator<std::pair<const int, V> >, false> Traits;
// FUNCTION: 0x005FFDE0 std::_Tree::_Copy
template class std::_Tree<Traits>;
