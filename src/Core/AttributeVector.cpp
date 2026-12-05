#include "PCH/CorePCH.h"
#include "SmartData/Attribute.h"
#include <vector>

typedef std::vector<SmartData::Attribute<bool> > BoolAttributes;

// FUNCTION: 0x00632AF0 std::vector<SmartData::Attribute<bool>>::erase
template BoolAttributes::iterator BoolAttributes::erase(iterator, iterator);
