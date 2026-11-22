// Keep the header's layout declarations separate from the VC8 STL implementation.
#define wstring VC8_wstring
#include <vector>
#undef wstring
#define pair AddInItemHeaderPair
#define vector AddInItemHeaderVector
#include "AddInItem.h"
#undef vector
#undef pair
// FUNCTION: 0x004A2670 std::vector<AddInItem>::resize
template class std::vector<AddInItem>;
