#include "SmartData/Attribute.h"
#include "Math/Vector4f.h"
#include "CreatureProperty.h"  // verified class header (tools/adopt.py)
extern "C" void __cdecl _invalid_parameter_noinfo();
class CCCreatureStats;

class CreatureProperties {
public:
    int pad0;
    CreatureProperty** first;
    CreatureProperty** last;
    CreatureProperty** GetProperty(unsigned index);
    __forceinline unsigned size() { return first == 0 ? 0 : (unsigned)(last-first); }
    __forceinline CreatureProperty*& operator[](unsigned index) {
        if (index >= size()) _invalid_parameter_noinfo();
        return first[index];
    }
    __forceinline CreatureProperty** AtInline(unsigned index) {
        if (index < size()) return &(*this)[index];
        return 0;
    }
    __forceinline float GetFloat(unsigned index) {
        if (index < size() && *AtInline(index))
            return (*GetProperty(index))->GetTotal();
        return 0.0f;
    }
};
class CCCreatureStats {
public:
    int pad0[0x190/4];
    CreatureProperties properties;
};
using Math::Vector4f;
class ThreatTable {
public:
    void UpdateAndSort(float amount, Vector4f* position);
};
class CCCombatData {
public:
    int combatState;
    int pad0[2];
    ThreatTable threatTable;
};
class Threat2B8 {
public:
    int pad0[2];
    unsigned count;
};
class CCCreature {
public:
    int pad0[0x120/4];
    Vector4f position;
    int pad1[(0x2B8-0x130)/4];
    Threat2B8* field2B8;
    int pad2[(0x7C4-0x2BC)/4];
    SmartData::Attribute<CCCreatureStats*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> stats;
    int pad3[(0xC60-0x7D4)/4];
    CCCombatData* combatData;
    void UpdateThreatTable();
};
// FUNCTION: 0x006AB620
void CCCreature::UpdateThreatTable() {
    if (combatData->combatState != 0) {
        float factor = stats.Get()->properties.GetFloat(0x28);
        float t = (float)((float)field2B8->count * 0.0010000000474974513);
        float amount = t * factor;
        combatData->threatTable.UpdateAndSort(amount, &position);
    }
}
