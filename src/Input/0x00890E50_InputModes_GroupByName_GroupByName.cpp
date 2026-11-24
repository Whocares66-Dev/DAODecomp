#include "InputModeGroup.h"

// InputModes' groups by name are WStringMap<InputModeGroup> (the library's InputModes::GroupByName).
// FUNCTION: 0x00890E50
template<> WStringMap<InputModeGroup>::WStringMap(InputModeGroup defaultValue)
{
    this->defaultValue = defaultValue;
}
