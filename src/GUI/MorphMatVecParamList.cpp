#include "GUI/MorphMatVecParamList.h"
#include <vector>

// From src/GUI/0x008007E0_GUI_MorphMatVecParamList_operator.cpp
// FUNCTION: 0x008007E0
GUI::MorphMatVecParamList &GUI::MorphMatVecParamList::operator=(const MorphMatVecParamList &other)
{
    std::vector<GUI::HeadPreset::MaterialVector>::operator=(other);
    return *this;
}
