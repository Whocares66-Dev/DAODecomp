#include <windows.h>
#include "InputModeGroup.h"  // verified class header (tools/adopt.py)
namespace InputModes {
class GroupByName {
public:
    std::map<ECBase::ECString, InputModeGroup> tree;
    ECBase::ECString name;
    InputModeGroup group;
    ~GroupByName();
};
}
// FUNCTION: 0x00890F00
InputModes::GroupByName::~GroupByName() {}
