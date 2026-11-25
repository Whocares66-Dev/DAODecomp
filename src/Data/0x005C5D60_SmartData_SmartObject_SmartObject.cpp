#include "SmartData/SmartObject.h"

// FUNCTION: 0x005C5D60
// The copy (Clone 0x004A9C80 passes *this) copies nothing: the source's members stay its own.
SmartData::SmartObject::SmartObject(const SmartObject&) : Attribute(ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >())
{
}
