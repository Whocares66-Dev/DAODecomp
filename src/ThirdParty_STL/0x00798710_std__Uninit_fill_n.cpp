#include <memory>
class SlotItemLocation {
public:
    SlotItemLocation(const SlotItemLocation&);
    virtual ~SlotItemLocation();
    char pad[28];
};
class EquipmentSet : public SlotItemLocation {
public:
    virtual ~EquipmentSet();
};
// FUNCTION: 0x00798710 std::_Uninit_fill_n<EquipmentSet*,unsigned int,EquipmentSet>
template void std::_Uninit_fill_n(EquipmentSet*, unsigned int, const EquipmentSet&, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
