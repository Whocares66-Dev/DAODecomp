#include <algorithm>
#include "AddInRecord.h"  // verified class header (tools/adopt.py)
__forceinline bool operator==(const AddInRecord& record, const AddInRecord& other) {
    return const_cast<AddInRecord*>(&record)->UidEqualsNoCase((void*)&other);
}
// FUNCTION: 0x005EDC50 std::_Find<AddInRecord*,AddInRecord>
template AddInRecord* std::_Find(AddInRecord*, AddInRecord*, const AddInRecord&);
