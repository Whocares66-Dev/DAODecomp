#pragma once
// AddInItemPriorityLess: the comparison functor the add-in list sort uses
// (std::sort over AddInItem with it: _Insertion_sort, _Median, _Make_heap ...
// 0x0049D6E0..0x004A2470). No data, no virtual functions. operator()
// (0x0049CFE0) takes both items by value (`ret 0x3A0` = 2 * sizeof(AddInItem)
// 0x1D0), orders them by the int at +0x13C (AddInItem::unk13C, "Priority":
// signed less-than), and destroys both copies with AddInItem's destructor
// 0x004844D0. ecx is never read.
#include "AddInItem.h"

class AddInItemPriorityLess
{
  public:
    bool operator()(AddInItem lhs, AddInItem rhs) // 0x0049CFE0
    {
        return lhs.priority < rhs.priority;
    }
};
