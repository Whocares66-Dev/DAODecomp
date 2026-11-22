#include "AddInItem.h"  // verified class header (tools/adopt.py)
namespace std {



}


class AddInItemPriorityLess {
public:
    bool operator()(AddInItem a, AddInItem b) const;
};
// FUNCTION: 0x0049CFE0
bool AddInItemPriorityLess::operator()(AddInItem a, AddInItem b) const {
    bool r = a.unk13C < b.unk13C;
    return r;
}


