#include <hash_map>
namespace Input { struct BindingList { int x; }; }
namespace stdext { template<> class hash_compare<int, std::less<int> > : public std::less<int> { public: enum { bucket_size = 4, min_buckets = 8 }; size_t operator()(int x) const { return x; } bool operator()(int a, int b) const { return a < b; } }; }
// FUNCTION: 0x00891200 stdext::_Hash<stdext::_Hmap_traits<int,Input::BindingList>>::lower_bound
template class stdext::hash_map<int, Input::BindingList>;
