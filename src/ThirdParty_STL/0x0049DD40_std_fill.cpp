#include "AddInItem.h"
#define pair _Compiler_pair
#include <algorithm>
#undef pair

// FUNCTION: 0x0049DD40 std::fill<AddInItem*>
namespace std {
template<> void fill<AddInItem*, AddInItem>(AddInItem* first, AddInItem* last, const AddInItem& value)
{
    for (; first != last; ++first)
        first->operator=((void*)&value);
}
}
