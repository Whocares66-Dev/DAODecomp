#pragma once

namespace ECBase
{
template <class T> class ECDynArray;
}
namespace Graphics
{
struct DisplayModeEntry;
enum MultisampleType
{
    Multisample_None = 0,
    Multisample_2x = 2,
    Multisample_3x = 3,
    Multisample_4x = 4,
    Multisample_5x = 5,
    Multisample_6x = 6,
    Multisample_7x = 7,
    Multisample_8x = 8,
    Multisample_9x = 9,
    Multisample_10x = 10,
    Multisample_11x = 11,
    Multisample_12x = 12,
    Multisample_13x = 13,
    Multisample_14x = 14,
    Multisample_15x = 15,
    Multisample_16x = 16
};
} // namespace Graphics

class IExternalDeviceCaps
{
  public:
    virtual ~IExternalDeviceCaps() = 0;
    virtual unsigned int GetMaxAnisotropy() = 0;
    virtual ECBase::ECDynArray<Graphics::MultisampleType> *GetMultisampleTypes() = 0;
    virtual ECBase::ECDynArray<Graphics::DisplayModeEntry> *GetDisplayModes() = 0;
};
