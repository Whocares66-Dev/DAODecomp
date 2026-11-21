#include <vector>
#include <algorithm>
#include <utility>
struct AddInItem { int d[10]; AddInItem& operator=(const AddInItem& o) { for (int i=0;i<10;++i) d[i]=o.d[i]; return *this; } bool operator==(const AddInItem& o) const { return d[0] == o.d[0]; } bool operator<(const AddInItem& o) const { return d[0] < o.d[0]; } };
// FUNCTION: 0x0049FDF0 stdext::_Unchecked_move_backward<AddInItem*,AddInItem*>
AddInItem* (*g_0_0)(AddInItem*, AddInItem*, AddInItem*) = &stdext::_Unchecked_move_backward<AddInItem*, AddInItem*>;
