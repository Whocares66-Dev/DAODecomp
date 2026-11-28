#pragma once

#include "ECBase/ECString.h"
#include "InputModeGroup.h"
#include "WStringMap.h"

// 0xE8 bytes: the groups by name, the three active slots, and the pushed groups
// by name. Its groups map's find (0x0088ECA0) and operator[] (0x008909D0) are
// out of line: src/ThirdParty_STL/0x0088ECA0_std_map_find.cpp.
class InputModes
{
  public:
    // The library's InputModes::GroupByName (constructor 0x00890E50, destructor
    // 0x00890F00).
    typedef WStringMap<InputModeGroup> GroupByName;

    InputModes();
    static InputModes *Get();

    bool AllowsInput(unsigned int *input);
    bool AllowsText(const ECBase::ECString &text);
    void Pop(const ECBase::ECString &name);
    void DefineGroup(const ECBase::ECString &name);
    InputModeGroup &Group(const ECBase::ECString &name);
    void Activate(int *slot, const ECBase::ECString &name);
    void Push(const ECBase::ECString *name);
    void Deactivate(int *slot, const ECBase::ECString &name);

    GroupByName groupByName;  // +0x00
    InputModeGroup *slots[3]; // +0xB0
    WStringMap<void *> map;   // +0xBC: the pushed groups by name (InputModeGroup*)
};
typedef char InputModes_size_must_be_0xE8[sizeof(InputModes) == 0xE8 ? 1 : -1];
