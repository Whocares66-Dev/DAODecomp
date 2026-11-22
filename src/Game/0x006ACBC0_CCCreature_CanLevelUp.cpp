// Supplement the partial VC8 wstring declaration with its default ctor.
// The verified header still supplies the complete storage layout.
#define capacity capacity; wstring()
#include "CreatureProperty.h"  // verified class header (tools/adopt.py)
#undef capacity
#include "C2DASource.h"  // verified class header (tools/adopt.py)
extern "C" void __cdecl _invalid_parameter_noinfo();
// Candidate for 0x006ACBC0 CCCreature::CanLevelUp.

namespace SmartData {
class Attribute {
public:
    virtual void vf0();
    void* Get();
    int pad[3];
};
}

class CreatureProperties {
public:
    int unk0;
    CreatureProperty** begin;
    CreatureProperty** end;
    CreatureProperty** GetProperty(unsigned int index);
    __forceinline unsigned int size() const { return begin == 0 ? 0 : (unsigned int)(end - begin); }
    __forceinline CreatureProperty*& operator[](unsigned int idx) {
        if (!(idx < size())) _invalid_parameter_noinfo();
        return begin[idx];
    }
    __forceinline CreatureProperty** Find(unsigned int idx) {
        if (idx < size()) { CreatureProperty** p = &(*this)[idx]; __assume(p != 0); return p; }
        return 0;
    }
};

class CCCreatureStats {
public:
    char pad0[0x190];
    CreatureProperties properties;
    int GetClass();
    bool HasAbility(unsigned int ability, int abilityType);
};

class GdaStore {
public:
    C2DASource* FindTable(unsigned int tableId);
};

struct RulesData {
    int unk0;
    GdaStore* gdaStore;
};

extern RulesData* g_rules;

class OnlineFeatures {
public:
    unsigned char HasAchievementByName(void* name);
};

class EclipseGame {
public:
    static EclipseGame* Get();
    OnlineFeatures* GetOnlineFeatures();
};

class CCCreature {
public:
    char pad0[0x7C4];
    SmartData::Attribute stats;
    bool CanLevelUp();
};

__forceinline double ReadStatValue(SmartData::Attribute* attr, unsigned int idx)
{
    CCCreatureStats* st = (CCCreatureStats*)attr->Get();
    CreatureProperty** slot = st->properties.Find(idx);
    if (slot && *slot) {
        CreatureProperty* o = *st->properties.GetProperty(idx);
        return o->GetTotal();
    }
    return 0.0f;
}

// FUNCTION: 0x006ACBC0
bool CCCreature::CanLevelUp()
{
    struct {
        char pad0[3]; bool result;
        union { float value; int rowVal; } property;
        char pad1[3]; bool flag;
        union { float points; int abilityId; } total;
        SmartData::Attribute* attr;
    } state;
    state.result = false;
    SmartData::Attribute* attr = &stats;
    state.attr = attr;
    state.property.value = ReadStatValue(attr, 0x22);
    state.total.points = ReadStatValue(attr, 0x23);
    state.total.points = state.total.points + state.property.value;
    state.property.value = ReadStatValue(attr, 0x24);
    state.flag = true;
    state.total.points = (volatile float&)state.property.value + state.total.points;
    if (!(state.total.points > 0.0f)) state.flag = false;
    state.property.value = ReadStatValue(attr, 0x26);
    if (state.property.value > 0.0f) {
        C2DASource* __restrict table = g_rules->gdaStore->FindTable(3);
        if (table != 0) {
            int cls = ((CCCreatureStats*)attr->Get())->GetClass();
            // The row-count slot (vf14) returns an int in this engine build.
            typedef int (__thiscall *RowCount)(C2DASource*);
            int rows = (*reinterpret_cast<RowCount**>(table))[5](table);
            for (int i = 0; i < rows; ++i) {
                state.property.rowVal = 0;
                bool ok = table->GetIntByRowIndex(i, 0x37760e31, &state.property.rowVal);
                if (ok && state.property.rowVal != 0 && state.property.rowVal == cls) {
                    std::wstring name;
                    if (table->GetIntByRowIndex(i, 0x4d8c23ab, &state.total.abilityId)) {
                        CCCreatureStats* s = (CCCreatureStats*)state.attr->Get();
                        if (!s->HasAbility((unsigned int)state.total.abilityId, 0)) {
                            if (table->GetStringByRowIndex(i, 0x1e6721d3, &name)) {
                                if (EclipseGame::Get()->GetOnlineFeatures()->HasAchievementByName(&name)) {
                                    state.result = true;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    bool bVar2;
    if (!state.flag && !state.result) {
        bVar2 = false;
    } else {
        bVar2 = true;
    }
    return bVar2;
}
