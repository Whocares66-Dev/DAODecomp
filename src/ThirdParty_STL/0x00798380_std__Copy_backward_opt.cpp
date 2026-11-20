#include <map>
#include <algorithm>
struct EquipmentData { std::map<int,int> m; int c,d; EquipmentData& operator=(const EquipmentData& o) { if(this != &o) { m=o.m; c=o.c; d=o.d; } return *this; } };
struct EquipmentSet { int pad; int a; EquipmentData data; int b; EquipmentSet& operator=(const EquipmentSet& o) { a=o.a; data=o.data; b=o.b; return *this; } };
// FUNCTION: 0x00798380 std::_Copy_backward_opt<EquipmentSet*,EquipmentSet*>
template EquipmentSet* __cdecl std::_Copy_backward_opt(EquipmentSet*, EquipmentSet*, EquipmentSet*, std::forward_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
