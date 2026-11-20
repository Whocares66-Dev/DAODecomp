#include <vector>
#include <algorithm>
struct AddInRecord { int d[169]; AddInRecord& operator=(const AddInRecord& o) { for (int i=0;i<169;++i) d[i]=o.d[i]; return *this; } bool operator==(const AddInRecord& o) const { return d[0] == o.d[0]; } bool operator<(const AddInRecord& o) const { return d[0] < o.d[0]; } };
// FUNCTION: 0x005F7280 stdext::_Unchecked_move_backward<AddInRecord*,AddInRecord*>
AddInRecord* (*g_0_0)(AddInRecord*, AddInRecord*, AddInRecord*) = &stdext::_Unchecked_move_backward<AddInRecord*, AddInRecord*>;
