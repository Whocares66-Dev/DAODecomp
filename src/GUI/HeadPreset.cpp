#include "GUI/HeadPreset.h"

template __declspec(noinline) void std::vector<GUI::HeadPreset::Texture>::_Tidy();
template __declspec(noinline) void std::vector<GUI::HeadPreset::MaterialVector>::_Tidy();
template __declspec(noinline) void std::vector<GUI::HeadPreset::MaterialValue>::_Tidy();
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

// FUNCTION: 0x007BC080
GUI::HeadPreset::~HeadPreset()
{
}

// FUNCTION: 0x007BDB90 ECBase::ECDynArray<GUI::HeadPreset::ModelWeight>::ECDynArray
template ECBase::ECDynArray<GUI::HeadPreset::ModelWeight>::ECDynArray(
    const ECBase::ECDynArray<GUI::HeadPreset::ModelWeight> &);

// FUNCTION: 0x007BFD80
GUI::HeadPreset::HeadPreset()
{
}
