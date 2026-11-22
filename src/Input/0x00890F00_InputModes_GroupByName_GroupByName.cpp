#include <windows.h>
#include "InputModeGroup.h"  // verified class header (tools/adopt.py)
namespace InputModes {
class GroupByName {
public:
    std::map<std::wstring, InputModeGroup> tree;
    std::wstring name;
    InputModeGroup group;
    ~GroupByName();
};
}
// FUNCTION: 0x00890F00
InputModes::GroupByName::~GroupByName() {}
