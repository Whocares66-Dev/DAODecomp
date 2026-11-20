#include <hash_map>
struct Compare : stdext::hash_compare<unsigned int> {
    Compare() {}
    Compare(const Compare&) {}
};
// FUNCTION: 0x00A2B6A0 stdext::_Hash::_Hash
template class stdext::hash_map<unsigned int, unsigned int, Compare>;
