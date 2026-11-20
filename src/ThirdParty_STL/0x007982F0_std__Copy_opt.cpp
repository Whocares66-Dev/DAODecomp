#include <algorithm>
#include <map>
struct EquipmentData { std::map<int,int> data; int unkC, unk10; EquipmentData& operator=(const EquipmentData& o) { if (this != &o) { data = o.data; unkC = o.unkC; unk10 = o.unk10; } return *this; } };
struct EquipmentSet { virtual void f(); int unk4; EquipmentData unk8; int unk1C; };
// FUNCTION: 0x007982F0 std::_Copy_opt<EquipmentSet*,EquipmentSet*>
template EquipmentSet* std::_Copy_opt(EquipmentSet*, EquipmentSet*, EquipmentSet*, std::forward_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);

