#include <hash_map>
#include <string>
namespace GUI {
struct AtlasEntry {
    int data[5];
    bool operator<(const AtlasEntry& r) const { return data[0] < r.data[0]; }
    bool operator==(const AtlasEntry& r) const { return data[0] == r.data[0]; }
};
}
namespace stdext {
template<> class hash_compare<std::wstring> {
public:
    enum { bucket_size=4, min_buckets=8 };
    hash_compare() {}
    hash_compare(const hash_compare&) {}
    size_t operator()(const std::wstring& s) const { return hash_value(s); }
    bool operator()(const std::wstring& a, const std::wstring& b) const { return a < b; }
};
}
// FUNCTION: 0x00523690 stdext::_Hash::_Hash
template class stdext::_Hash<stdext::_Hmap_traits<std::wstring, GUI::AtlasEntry, stdext::hash_compare<std::wstring>, std::allocator<std::pair<const std::wstring, GUI::AtlasEntry> >, false> >;
