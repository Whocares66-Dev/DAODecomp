#include "AddInItem.h"

namespace std {
template<class ForwardIterator1, class ForwardIterator2>
void iter_swap(ForwardIterator1, ForwardIterator2);
}

// FUNCTION: 0x0049D630 std::iter_swap<AddInItem*,AddInItem*>
namespace std {
template<> void iter_swap<AddInItem*, AddInItem*>(AddInItem* a, AddInItem* b)
{
    AddInItem tmp(*a);
    *a = *b;
    *b = tmp;
}
}
