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

    bool AllowsInput(const int *input);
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

// A group switched on or off in one of the three slots, as the game modes do it
// inline: the slot index is a local copy, the name the caller's temporary.
inline void ActivateInputMode(int slotIndex, const ECBase::ECString &name)
{
    int slot = slotIndex;
    InputModes::Get()->Activate(&slot, name);
}

inline void DeactivateInputMode(int slotIndex, const ECBase::ECString &name)
{
    int slot = slotIndex;
    InputModes::Get()->Deactivate(&slot, name);
}

// A named group pushed onto (and popped from) the input modes; the name is the
// caller's temporary.
__forceinline void PushInputMode(const ECBase::ECString &name)
{
    InputModes::Get()->Push(&name);
}

__forceinline void PopInputMode(const ECBase::ECString &name)
{
    InputModes::Get()->Pop(name);
}

// ActivateInputMode on the caller's own slot variable (no local copy).
__forceinline void ActivateInputModeSlot(const int &slot, const ECBase::ECString &name)
{
    InputModes::Get()->Activate(const_cast<int *>(&slot), name);
}
