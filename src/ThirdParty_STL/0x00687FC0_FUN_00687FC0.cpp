// best attempt, score 4 (0 = match), GPT-6.1 Terra (Codex): Score 4, zero byte differences; NAME: 0x0067BA40 std::_Tree_const_iterator::operator-- cannot be right because the VC8 STL header emits std::_Tree<...>::const_iterator::_Dec at that address, and the existing matched source identifies it as _Dec. Key with two unsigned words and lexicographic comparison reproduces every instruction.
#include <map>
struct Key { unsigned lo, hi; bool operator<(const Key& b) const { return hi < b.hi || (hi == b.hi && lo < b.lo); } };
struct Value { int x[4]; };
// Inserts a key and value into an ordered map if the key is absent.
// FUNCTION: 0x00687FC0 std::_Tree::insert
template class std::map<Key, Value>;
