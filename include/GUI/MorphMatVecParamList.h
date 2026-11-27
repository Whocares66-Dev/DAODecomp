#pragma once
// GUI::MorphMatVecParamList: a std::vector of HeadPreset::MaterialVector (the
// vector is the whole object, 0x10 bytes). Its only function is the out-of-line
// operator= 0x008007E0, which calls vector<MaterialVector>::operator=
// 0x00800060 and returns this.
#include "GUI/HeadPreset.h"
#include <vector>

namespace GUI {
class MorphMatVecParamList : public std::vector<HeadPreset::MaterialVector> {
public:
  MorphMatVecParamList &
  operator=(const MorphMatVecParamList &other); // 0x008007E0
};
} // namespace GUI
typedef char GUI__MorphMatVecParamList_size
    [sizeof(GUI::MorphMatVecParamList) == 0x10 ? 1 : -1];
