#include "GUI/MorphTextureParamList.h"

template __declspec(noinline) std::vector<GUI::HeadPreset::Texture> &std::vector<GUI::HeadPreset::Texture>::operator=(
    const std::vector<GUI::HeadPreset::Texture> &);

// FUNCTION: 0x00800800
GUI::MorphTextureParamList &GUI::MorphTextureParamList::operator=(const MorphTextureParamList &other)
{
    std::vector<HeadPreset::Texture>::operator=(other);
    return *this;
}
