#include <hash_map>
#include <string>
struct HashCompare {
    enum { bucket_size = 4, min_buckets = 8 };
    size_t operator()(int x) const { return x; }
    bool operator()(int a, int b) const { return a < b; }
};
// Inserts a key and value into a hash map.
// FUNCTION: 0x005CAE50 stdext::_Hash::insert
template class stdext::hash_map<int, std::wstring, HashCompare>;
