#include "CreatureProperties.h"
#include "CreatureProperty.h"
#include "CCCreatureStats.h"
#include "CCCreature.h"
#include "SmartData/Attribute.h"

// FUNCTION: 0x006AB5B0
void CCCreature::SetMaxHealth(int value)
{
    if (stats.Get() != 0)
    {
        float fv = (float)value;
        CreatureProperties* props = &(*stats.GetValueAddress())->properties;
        if (props->size() > 7 && (*props)[7] != 0)
        {
            CreatureProperty** pp = props->GetProperty(7);
            CreatureProperty* o = *pp;
            o->SetCurrent(fv);
        }
        props->dirty = 1;
    }
}
