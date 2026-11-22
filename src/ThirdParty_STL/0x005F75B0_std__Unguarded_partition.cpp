#include <algorithm>
#include <functional>
struct AddInRecord {
    char pad[0x154];
    int sortKey;
    char rest[0x14c];
    AddInRecord(const AddInRecord&);
    AddInRecord& operator=(const AddInRecord&);
    ~AddInRecord();
};
__forceinline bool operator<(AddInRecord a, AddInRecord b) { return a.sortKey < b.sortKey; }
namespace std { template<> struct less<AddInRecord> { __forceinline bool operator()(const AddInRecord& a, const AddInRecord& b) const { return a < b; } }; }
// FUNCTION: 0x005F75B0 std::_Unguarded_partition<AddInRecord*>
template std::pair<AddInRecord*, AddInRecord*> std::_Unguarded_partition(AddInRecord*, AddInRecord*, std::less<AddInRecord>);

