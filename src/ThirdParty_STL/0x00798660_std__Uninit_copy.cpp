#include <memory>
class SlotItemLocation {
public:
    SlotItemLocation(const SlotItemLocation&);
    virtual ~SlotItemLocation();
    char pad04[0x1c];
};
class EquipmentSet : public SlotItemLocation {
public:
    virtual ~EquipmentSet();
};
// FUNCTION: 0x00798660 std::_Uninit_copy<EquipmentSet*,EquipmentSet*>
template EquipmentSet* std::_Uninit_copy(EquipmentSet*, EquipmentSet*, EquipmentSet*, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
