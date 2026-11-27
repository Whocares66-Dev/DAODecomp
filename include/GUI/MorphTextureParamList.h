#pragma once
// GUI::MorphTextureParamList: a std::vector of HeadPreset::Texture (the vector
// is the whole object, 0x10 bytes). Its only function is the out-of-line
// operator= 0x00800800, which calls vector<Texture>::operator= 0x008001D0 and
// returns this.
#include "GUI/HeadPreset.h"
#include <vector>

namespace GUI {
class MorphTextureParamList : public std::vector<HeadPreset::Texture> {
public:
  MorphTextureParamList &
  operator=(const MorphTextureParamList &other); // 0x00800800
};
} // namespace GUI
typedef char GUI__MorphTextureParamList_size
    [sizeof(GUI::MorphTextureParamList) == 0x10 ? 1 : -1];
