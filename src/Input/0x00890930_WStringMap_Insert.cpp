#include "InputModeGroup.h"

// WStringMap<InputModeGroup>::Insert (the library's std::map<std::wstring,InputModeGroup>::insert): InputModes'
// DefineGroup 0x00890AE0 calls it with the name and a new group.
// FUNCTION: 0x00890930
template<> bool WStringMap<InputModeGroup>::Insert(const ECBase::ECString& key, const InputModeGroup& value)
{
    return map.insert(Map::value_type(key, value)).second;
}
