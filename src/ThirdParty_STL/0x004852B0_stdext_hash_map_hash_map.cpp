#include <hash_set>
#include <vector>
namespace GUI { struct SharedMapEntry { std::vector<int> v; int d[6]; bool operator==(const SharedMapEntry& o) const { return d[0] == o.d[0]; } bool operator<(const SharedMapEntry& o) const { return d[0] < o.d[0]; } operator size_t() const { return d[0]; } }; }
typedef stdext::_Hset_traits<GUI::SharedMapEntry, stdext::hash_compare<GUI::SharedMapEntry>, std::allocator<GUI::SharedMapEntry>, false> Traits;
// FUNCTION: 0x004852B0 stdext::_Hash::_Hash
template class stdext::_Hash<Traits>;
