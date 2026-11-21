#include <d3d9.h>
#include <hash_map>
struct HashIdentity {
    enum { bucket_size = 4, min_buckets = 8 };
    size_t operator()(int key) const { return key; }
    bool operator()(int a, int b) const { return a < b; }
};
typedef stdext::_Hmap_traits<int, IDirect3DQuery9*, HashIdentity, std::allocator<std::pair<const int, IDirect3DQuery9*> >, false> Traits;
// FUNCTION: 0x008779C0 stdext::_Hash::equal_range
template class stdext::_Hash<Traits>;
