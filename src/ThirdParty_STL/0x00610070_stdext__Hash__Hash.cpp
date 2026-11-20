#include <hash_set>
#include <vector>
namespace GUI {
struct SharedMapEntry {
    std::vector<int> v;
    int d[6];
    bool operator==(const SharedMapEntry& o) const { return d[0] == o.d[0]; }
    bool operator<(const SharedMapEntry& o) const { return d[0] < o.d[0]; }
    operator size_t() const { return d[0]; }
};
struct SharedMapHashTraits : stdext::_Hset_traits<SharedMapEntry, stdext::hash_compare<SharedMapEntry>, std::allocator<SharedMapEntry>, false> {
    SharedMapHashTraits(const key_compare& c) : stdext::_Hset_traits<SharedMapEntry, key_compare, allocator_type, false>(c) {}
};
}
// FUNCTION: 0x00610070 stdext::_Hash<GUI::SharedMapHashTraits>::_Hash
template class stdext::_Hash<GUI::SharedMapHashTraits>;

