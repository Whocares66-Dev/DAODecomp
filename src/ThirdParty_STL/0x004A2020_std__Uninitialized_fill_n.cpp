#include <vector>
#include <list>
#include <map>
#include <set>
#include <deque>
#include <string>
#include <algorithm>
#include <memory>
#include <utility>
#include <hash_map>
// Keep the verified header's layout declarations separate from the VC8 templates.
#define wstring AddInItemHeaderWstring
#define pair AddInItemHeaderPair
#define vector AddInItemHeaderVector
#include "AddInItem.h"
#undef vector
#undef pair
#undef wstring

// FUNCTION: 0x004A2020 std::vector<AddInItem>::_Ufill
template class std::vector<AddInItem>;

