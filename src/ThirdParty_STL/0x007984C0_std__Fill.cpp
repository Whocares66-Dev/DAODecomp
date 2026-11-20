#include <algorithm>
#include <map>
struct EquipmentData { std::map<int,int> data; int unkC, unk10; EquipmentData& operator=(const EquipmentData& o) { if (this != &o) { data = o.data; unkC = o.unkC; unk10 = o.unk10; } return *this; } };
struct EquipmentSet { virtual void f(); int unk4; EquipmentData unk8; int unk1C; };
// FUNCTION: 0x007984C0 std::_Fill<EquipmentSet*,EquipmentSet>
template void std::_Fill(EquipmentSet*, EquipmentSet*, const EquipmentSet&);
