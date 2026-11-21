#include <hash_map>
struct IdentityHash : stdext::hash_compare<unsigned int> {
    size_t operator()(unsigned int x) const { return x; }
    bool operator()(unsigned int a, unsigned int b) const { return a < b; }
};
// FUNCTION: 0x006FE370 stdext::_Hash<stdext::_Hmap_traits<unsigned int,int>>::lower_bound
template class stdext::hash_map<unsigned int,int,IdentityHash>;
