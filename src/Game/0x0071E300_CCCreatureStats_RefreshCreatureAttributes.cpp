#include "CCCreatureStats.h"
#include "CCCreature.h"
#include "CCreatureAttribute.h"

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

typedef ECBase::ECDynArray<CCreatureAttribute*> AttributeList;
typedef SmartData::Attribute<AttributeList, SmartData::IndexedPointerMemberLookup> ListAttribute;
typedef SmartData::Attribute<float> FloatAttribute;

static __forceinline void AppendAttribute(ListAttribute& list, CCreatureAttribute* attribute)
{
    AttributeList* values = list.GetValueAddress();
    values->push_back(attribute);
}

// FUNCTION:0x0071E300
void CCCreatureStats::RefreshCreatureAttributes() {
    bool dirty = properties.dirty;
    _ReadWriteBarrier();
    if (dirty) {
        unsigned count = creature->attributes.GetValueAddress()->size();
        for (unsigned i = 0; i < count; ++i) {
            if (i == 27) {
                CCreatureAttribute*& a = creature->attributes.GetValueAddress()->operator[](i);
                float value = properties.GetTotal(27);
                if (a->total.Get() != (int)value) {
                    SetClassName((int)properties.GetTotal(27));
                    SetClassHasMana((int)properties.GetTotal(27));
                }
            }
            if (properties.ForScript_GetCreaturePropertyType(i) == 3) {
                {
                    FloatAttribute& attr = creature->attributes.GetValueAddress()->operator[](i)->current;
                    float value = properties.GetCurrent(i);
                    attr.Set(value);
                }
                {
                    FloatAttribute& attr = creature->attributes.GetValueAddress()->operator[](i)->total;
                    float value = properties.GetTotal(i);
                    attr.Set(value);
                }
                {
                    FloatAttribute& attr = creature->attributes.GetValueAddress()->operator[](i)->modifier;
                    float value = properties.GetModifier(i);
                    attr.Set(value);
                }
            } else if (properties.ForScript_GetCreaturePropertyType(i) == 1) {
                {
                    FloatAttribute& attr = creature->attributes.GetValueAddress()->operator[](i)->base;
                    float value = properties.GetBase(i);
                    attr.Set(value);
                }
                {
                    FloatAttribute& attr = creature->attributes.GetValueAddress()->operator[](i)->total;
                    float value = properties.GetTotal(i);
                    attr.Set(value);
                }
                {
                    FloatAttribute& attr = creature->attributes.GetValueAddress()->operator[](i)->modifier;
                    float value = properties.GetModifier(i);
                    attr.Set(value);
                }
            } else {
                FloatAttribute& attr = creature->attributes.GetValueAddress()->operator[](i)->total;
                float value = properties.GetTotal(i);
                attr.Set(value);
            }
        }
        if (creatureAbilities) {
            unsigned n = properties.heroicProperties.size();
            CCCreature* heroicOwner = creature;
            bool changed = false;
            if (heroicOwner->heroicStats.GetValueAddress()->size() != n) {
                heroicOwner->heroicStats.GetValueAddress()->Clear(false);
                creature->heroicStats.GetValueAddress()->ReserveIfAboveSize(n);
                changed = true;
            }
            for (unsigned i = 0; i < n; ++i) {
                if (changed == true) {
                    AppendAttribute(creature->heroicStats, new CCreatureAttribute);
                }
                {
                    FloatAttribute& attr = creature->heroicStats.GetValueAddress()->operator[](i)->base;
                    float value = properties.GetBase(i + 1000);
                    attr.Set(value);
                }
                {
                    FloatAttribute& attr = creature->heroicStats.GetValueAddress()->operator[](i)->total;
                    float value = properties.GetTotal(i + 1000);
                    attr.Set(value);
                }
            }
            n = CreatureProperties::s_partyProperties.size();
            changed = false;
            CCCreature* partyOwner = creature;
            if (partyOwner->heroicPartyStats.GetValueAddress()->size() != n) {
                partyOwner->heroicPartyStats.GetValueAddress()->Clear(false);
                creature->heroicPartyStats.GetValueAddress()->ReserveIfAboveSize(n);
                changed = true;
            }
            for (unsigned i = 0; i < n; ++i) {
                if (changed == true) {
                    AppendAttribute(creature->heroicPartyStats, new CCreatureAttribute);
                }
                {
                    FloatAttribute& attr = creature->heroicPartyStats.GetValueAddress()->operator[](i)->base;
                    float value = properties.GetBase(i + 2000);
                    attr.Set(value);
                }
                {
                    FloatAttribute& attr = creature->heroicPartyStats.GetValueAddress()->operator[](i)->total;
                    float value = properties.GetTotal(i + 2000);
                    attr.Set(value);
                }
            }
        }
        properties.dirty = false;
    }
}
