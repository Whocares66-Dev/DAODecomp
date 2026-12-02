#include "XMLParser2/XMLAttributes.h"

template <> void std::list<Online::StringMap::value_type>::clear();

typedef ECBase::ECHashMap<ECBase::ECString, ECBase::ECString, ECBase::ECHashParams<ECBase::ECString> > AttributeMap;
template __forceinline AttributeMap::~ECHashMap();

// FUNCTION: 0x004847A0
XMLParser2::XMLAttributes::~XMLAttributes()
{
}
