#include <algorithm>
class AddInRecord {
public:
    int pad[0xa9];
    bool UidEqualsNoCase(void* other);
    __forceinline bool operator==(const AddInRecord& other) const {
        return const_cast<AddInRecord*>(this)->UidEqualsNoCase((void*)&other);
    }
};
// FUNCTION: 0x005EDC50 std::_Find<AddInRecord*,AddInRecord>
template AddInRecord* std::_Find(AddInRecord*, AddInRecord*, const AddInRecord&);
