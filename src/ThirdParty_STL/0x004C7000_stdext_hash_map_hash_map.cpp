#include <hash_map>
#include <string>
struct Value20 {
    int data[5];
    bool operator<(const Value20& other) const { return data[0] < other.data[0]; }
    bool operator==(const Value20& other) const { return data[0] == other.data[0]; }
};
// Stateless string comparator: the constructor does not copy comparator state.
struct WStringHashCompare {
    enum { bucket_size = 4, min_buckets = 8 };
    WStringHashCompare() {}
    WStringHashCompare(const WStringHashCompare&) {}
    size_t operator()(const std::wstring& key) const { return stdext::hash_compare<std::wstring>()(key); }
    bool operator()(const std::wstring& a, const std::wstring& b) const { return a < b; }
};
// FUNCTION: 0x004C7000 stdext::_Hash<>::_Hash
template class stdext::hash_map<std::wstring, Value20, WStringHashCompare>;
