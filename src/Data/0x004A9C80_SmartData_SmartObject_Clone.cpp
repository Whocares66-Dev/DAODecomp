#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
// Candidate for 0x004A9C80 SmartData::SmartObject::Clone.



// FUNCTION: 0x004A9C80
void* SmartData::SmartObject::Clone()
{
    return new SmartObject(*this);
}
