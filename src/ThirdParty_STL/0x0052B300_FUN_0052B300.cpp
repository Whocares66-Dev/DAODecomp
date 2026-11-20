#include <map>
struct Key { int unk0; int unk4; bool operator<(const Key& other) const { return unk4 < other.unk4; } };
struct Value { int unk0, unk4, unk8; };
typedef std::_Tmap_traits<Key, Value, std::less<Key>, std::allocator<std::pair<const Key, Value> >, true> Traits;
// Inserts a value into a multi-key tree using its ordering key.
// FUNCTION: 0x0052B300 std::_Tree::insert
template class std::_Tree<Traits>;
