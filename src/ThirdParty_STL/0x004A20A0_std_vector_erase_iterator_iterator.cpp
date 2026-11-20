#include <vector>
struct AddInItem { int d[116]; ~AddInItem(); bool operator==(const AddInItem& o) const { return d[0] == o.d[0]; } bool operator<(const AddInItem& o) const { return d[0] < o.d[0]; } };
// FUNCTION: 0x004A20A0 std::vector<AddInItem>::erase
template class std::vector<AddInItem>;
