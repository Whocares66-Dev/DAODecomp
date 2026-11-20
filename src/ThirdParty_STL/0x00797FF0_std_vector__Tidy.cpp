#include <vector>
struct EquipmentSet {
    virtual ~EquipmentSet() {}
    int data[7];
};
// FUNCTION: 0x00797FF0 std::vector<EquipmentSet>::_Tidy
template class std::vector<EquipmentSet>;
