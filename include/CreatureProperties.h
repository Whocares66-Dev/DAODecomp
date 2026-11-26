#pragma once
#include "ECBase/ECDynArray.h"
class CreatureProperty;
class CreatureProperties : public ECBase::ECDynArray<CreatureProperty*> {
public:
    CreatureProperties();  // 0x00796AD0
    ~CreatureProperties();  // 0x00796A50
    CreatureProperty** GetProperty(unsigned int index);
    float GetTotal(unsigned int id);
    float GetBase(unsigned int id);      // 0x006436B0
    float GetCurrent(unsigned int id);   // 0x006437A0
    float GetModifier(unsigned int id);  // 0x00643890
    void RegenerateAll(int elapsed);
    void CloneDefaultProperties();
    ECBase::ECDynArray<CreatureProperty*> heroicProperties;
    bool dirty;
    static ECBase::ECDynArray<CreatureProperty*> s_partyProperties;
    static ECBase::ECDynArray<CreatureProperty*> s_defaultProperties;
};
