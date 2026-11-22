// Keep the verified header's legacy library declarations separate from MSVC STL.
#define std AddInRecordTypes
#include "AddInRecord.h"
#undef std
#include <vector>

// FUNCTION: 0x005F85F0 std::vector<AddInRecord>::resize
template class std::vector<AddInRecord>;
