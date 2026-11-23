#pragma once
#include "ECBase/ECDynArray.h"
class CreatureProperty;
class CreatureProperties : public ECBase::ECDynArray<CreatureProperty*> {
public:
    CreatureProperty** GetProperty(unsigned int index);
    float GetTotal(unsigned int id);
    void RegenerateAll(int elapsed);
    void CloneDefaultProperties();
    ECBase::ECDynArray<CreatureProperty*> heroicProperties;
    bool dirty;
    static ECBase::ECDynArray<CreatureProperty*> s_partyProperties;
    static ECBase::ECDynArray<CreatureProperty*> s_defaultProperties;
};
