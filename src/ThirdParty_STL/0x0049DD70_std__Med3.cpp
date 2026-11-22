#include "AddInItem.h"

class AddInItemPriorityLess {
public:
    bool operator()(AddInItem, AddInItem) const;
};

namespace std {
template<class ForwardIterator1, class ForwardIterator2>
void iter_swap(ForwardIterator1, ForwardIterator2);
template<> void iter_swap<AddInItem*, AddInItem*>(AddInItem*, AddInItem*);

// VC8 algorithm implementation, isolated from utility's conflicting pair definition.
template<class _RanIt, class _Pr> inline
void _Med3(_RanIt _First, _RanIt _Mid, _RanIt _Last, _Pr _Pred)
{
    if (_Pred(*_Mid, *_First))
        std::iter_swap(_Mid, _First);
    if (_Pred(*_Last, *_Mid))
        std::iter_swap(_Last, _Mid);
    if (_Pred(*_Mid, *_First))
        std::iter_swap(_Mid, _First);
}
}
// FUNCTION: 0x0049DD70 std::_Med3<AddInItem*,AddInItemPriorityLess>
template void std::_Med3(AddInItem*, AddInItem*, AddInItem*, AddInItemPriorityLess);
