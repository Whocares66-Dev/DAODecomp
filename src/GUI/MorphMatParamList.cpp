#include "GUI/MorphMatParamList.h"
#include <vector>

// From src/GUI/0x008007C0_GUI_MorphMatParamList_operator.cpp
// FUNCTION: 0x008007C0
GUI::MorphMatParamList& GUI::MorphMatParamList::operator=(const MorphMatParamList& other)
{
    std::vector<HeadPreset::MaterialValue>::operator=(other);
    return *this;
}
