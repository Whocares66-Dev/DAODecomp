#pragma once
#include <string>
#include <vector>
#include "CreatureProperty.h"
#include "DerivedFunctionality.h"
class CreatureProperties;

class CreaturePropertyDerived : public CreatureProperty, public DerivedFunctionality
{
  public:
    virtual int vf00();                                         /* override slot 0, not yet matched */
    virtual CreatureProperty *Clone(CreatureProperties *stats); // override slot 2, matched, 0x0079C910
    virtual float GetTotal();                                   // override slot 3, matched, 0x0079C970
    virtual int GetSaveStructType();                            /* override slot 15, not yet matched, named after
                                                                   CreaturePropertyAttribute::GetSaveStructType */
    CreaturePropertyDerived(CreatureProperties *container, int engineLink);
    CreaturePropertyDerived(CreaturePropertyDerived *source, CreatureProperties *stats) throw()
        : CreatureProperty(source), DerivedFunctionality(source, stats)
    {
    }
};
