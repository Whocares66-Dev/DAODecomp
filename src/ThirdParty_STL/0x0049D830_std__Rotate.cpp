// Keep the compiler utility implementation separate from AddInItem.h's pair.
#define pair _Compiler_pair
#include <algorithm>
#undef pair
#include "AddInItem.h"
// FUNCTION: 0x0049D830 std::_Rotate<AddInItem*,int,AddInItem>
template void std::_Rotate(AddInItem*, AddInItem*, AddInItem*, int*, AddInItem*);
