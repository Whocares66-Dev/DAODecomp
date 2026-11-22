// Keep the header's reconstructed library declarations separate from the
// toolchain STL used to instantiate this function.
#define std AddInRecordLibrary
#include "AddInRecord.h"
#undef std
#include <vector>

// FUNCTION: 0x005DC4D0 std::vector<AddInRecord>::clear
template void std::vector<AddInRecord>::clear();
