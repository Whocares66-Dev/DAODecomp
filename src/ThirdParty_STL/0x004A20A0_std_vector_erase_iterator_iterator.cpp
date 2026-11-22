#define wstring VC8_wstring
#define pair VC8_pair
#include <vector>
#undef pair
#undef wstring
// Preserve the header's layout-only member vectors alongside the VC8 container.
#define vector AddInItemVectorLayout
#include "AddInItem.h"
#undef vector

// FUNCTION: 0x004A20A0 std::vector<AddInItem>::erase
template std::vector<AddInItem>::iterator std::vector<AddInItem>::erase(iterator, iterator);
