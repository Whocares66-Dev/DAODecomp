#include <windows.h>
#include <map>
#include <string>

// The group header describes its embedded maps with separate VC8 layout types.
#define std GroupStorage
#include "InputModeGroup.h"
#undef std

// The input modes header supplies a distinct view of the outer map.
namespace InputModesLayout {
namespace std { using ::std::pair; }
#include "InputModes.h"
}

typedef InputModesLayout::InputModeGroup Group;
typedef InputModesLayout::std::wstring Name;

// FUNCTION: 0x00890930
template<>
bool InputModesLayout::std::map<Name, Group>::insert(const void* name, const Group& group)
{
    typedef ::std::map<::std::wstring, Group> NativeMap;
    return reinterpret_cast<NativeMap*>(this)->insert(
        NativeMap::value_type(*static_cast<const ::std::wstring*>(name), group)).second;
}
