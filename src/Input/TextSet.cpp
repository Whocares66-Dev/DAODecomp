#include "../../include/InputModeGroup.h"

// The map's value (key and flag) is the caller's temporary (no /GS buffer cookie, as the original): built inside the
// one full expression.
// From src/Input/0x0088F5A0_InputModeGroup_TextSet_Insert.cpp
// FUNCTION: 0x0088F5A0
template<> bool WStringMap<unsigned char>::Insert(const ECBase::ECString& key, const unsigned char& value)
{
    return map.insert(Map::value_type(key, value)).second;
}

// From src/Input/0x0088F930_InputModeGroup_TextSet_TextSet_constInputModeGroup_TextSet.cpp
// FUNCTION: 0x0088F930
template<> WStringMap<unsigned char>::WStringMap(const WStringMap& other)
    : map(other.map), name(other.name)
{
    defaultValue = other.defaultValue;
}

// From src/Input/0x0088F9A0_InputModeGroup_TextSet_TextSet.cpp
// FUNCTION: 0x0088F9A0
template<> WStringMap<unsigned char>::WStringMap(unsigned char defaultValue)
{
    this->defaultValue = defaultValue;
}
