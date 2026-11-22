#include <vector>
// Keep the verified header's layout declarations separate from the VC8 STL.
#define std AddInItemHeaderStd
#include "AddInItem.h"
#undef std

// FUNCTION: 0x004A1FD0 std::vector<AddInItem>::_Tidy
template void std::vector<AddInItem>::_Tidy();
