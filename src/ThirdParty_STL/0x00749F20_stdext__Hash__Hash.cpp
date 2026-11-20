#include <hash_map>
struct Compare : stdext::hash_compare<__int64> {
    Compare() {}
    Compare(const Compare&) {}
};
// FUNCTION: 0x00749F20 stdext::_Hash::_Hash
template class stdext::hash_map<__int64, __int64, Compare>;
