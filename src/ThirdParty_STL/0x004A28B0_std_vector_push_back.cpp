// Keep the compiler vector implementation while retaining the verified
// header's compact vector declarations for AddInItem's embedded members.
#define pair _Compiler_pair
#define wstring _Compiler_wstring
#include <vector>
#undef wstring
#undef pair
#define vector _Header_vector
#include "AddInItem.h"
#undef vector
// FUNCTION: 0x004A28B0 std::vector<AddInItem>::push_back
template void std::vector<AddInItem>::push_back(const AddInItem&);
