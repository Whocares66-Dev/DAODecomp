#include <map>
#include "InputModeGroup.h"

// InputModes' groups by name (WStringMap<InputModeGroup>::Map): the only std::map<ECString, InputModeGroup> in the
// exe. Its find and operator[] are out of line, called by InputModes::Pop, DefineGroup, Group, Activate, Push and
// Deactivate (the address library had them as InputModes::FindName and InputModes::GroupAt).
// FUNCTION: 0x0088ECA0 std::_Tree<std::_Tmap_traits<ECBase::ECString,InputModeGroup>>::find
// FUNCTION: 0x008909D0 std::map<ECBase::ECString,InputModeGroup>::operator[]
template class std::map<ECBase::ECString, InputModeGroup>;
template class std::_Tree<std::_Tmap_traits<ECBase::ECString, InputModeGroup, std::less<ECBase::ECString>,
    std::allocator<std::pair<const ECBase::ECString, InputModeGroup> >, false> >;
