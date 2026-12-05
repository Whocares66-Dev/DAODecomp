#include "PCH/GUIPCH.h"
#include "GUI/HeadPreset.h"

template __declspec(noinline) std::vector<GUI::HeadPreset::Texture>::~vector();
template __declspec(noinline) std::vector<GUI::HeadPreset::MaterialVector>::~vector();
template __declspec(noinline) std::vector<GUI::HeadPreset::MaterialValue>::~vector();
template <> inline ECBase::ECDynArray<GUI::HeadPreset::Texture>::~ECDynArray()
{
}
template <> inline ECBase::ECDynArray<GUI::HeadPreset::MaterialVector>::~ECDynArray()
{
}
template <> inline ECBase::ECDynArray<GUI::HeadPreset::MaterialValue>::~ECDynArray()
{
}
template <> inline ECBase::ECDynArray<GUI::HeadPreset::ModelWeight>::~ECDynArray()
{
}
template <> inline ECBase::ECDynArray<ECBase::ECString>::~ECDynArray()
{
}

// FUNCTION: 0x007BDB90 ECBase::ECDynArray<GUI::HeadPreset::ModelWeight>::ECDynArray
template ECBase::ECDynArray<GUI::HeadPreset::ModelWeight>::ECDynArray(
    const ECBase::ECDynArray<GUI::HeadPreset::ModelWeight> &);
