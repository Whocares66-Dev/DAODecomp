#include "CCCreature.h"
#include "CCItem.h"

typedef SmartData::Attribute<int> ItemProperty;

template <> __declspec(nothrow) int ECBase::ECDynArray<ItemProperty>::IndexOf(const ItemProperty &);
template <> __declspec(noalias) SmartData::Attribute<int>::Attribute(const int &) throw();
// FUNCTION: 0x006B3540
void CCCreature::ForScript_RemoveItemProperty(CCItem *self, unsigned int propertyId)
{
    CCItem *item = self;
    ECBase::ECDynArray<ItemProperty> properties(*item->properties.GetValueAddress());
    int index;
    {
        ItemProperty property(*(int *)&(self = (CCItem *)propertyId));
        index = properties.IndexOf(property);
    }
    if (index != -1)
    {
        *(bool *)&self = item->IsCurrentVfxProperty(propertyId);
        item->RemovePropertyEffects(this, index);
        item->RemoveProperty(propertyId);
        if (*(bool *)&self)
        {
            item->ApplyLastOnHitPropertyVfx(item);
        }
    }
}
