#include <vector>
struct AddInXmlEntry { int data[177]; ~AddInXmlEntry(); bool operator==(const AddInXmlEntry& o) const { return data[0] == o.data[0]; } bool operator<(const AddInXmlEntry& o) const { return data[0] < o.data[0]; } };
// FUNCTION: 0x005F7D60 std::vector<AddInXmlEntry>::erase
template class std::vector<AddInXmlEntry>;
