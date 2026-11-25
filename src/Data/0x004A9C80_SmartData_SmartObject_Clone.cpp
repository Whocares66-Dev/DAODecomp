// Candidate for 0x004A9C80 SmartData::SmartObject::Clone.

#include "SmartData/SmartObject.h"


// FUNCTION: 0x004A9C80
SmartData::SmartObject* SmartData::SmartObject::Clone()
{
    return new SmartObject(*this);
}
