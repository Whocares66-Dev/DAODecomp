#pragma once
// GUI::MorphMatParamList: a std::vector of HeadPreset::MaterialValue (the
// vector is the whole object, 0x10 bytes). Its only function is the out-of-line
// operator= 0x008007C0, which calls vector<MaterialValue>::operator= 0x007FFF10
// and returns this.
#include "GUI/HeadPreset.h"
#include <vector>

namespace GUI {
class MorphMatParamList : public std::vector<HeadPreset::MaterialValue> {
public:
  MorphMatParamList &operator=(const MorphMatParamList &other); // 0x008007C0
};
} // namespace GUI
typedef char GUI__MorphMatParamList_size[sizeof(GUI::MorphMatParamList) == 0x10
                                             ? 1
                                             : -1];
