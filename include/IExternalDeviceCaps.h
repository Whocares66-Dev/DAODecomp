#pragma once

namespace ECBase
{
template <class T> class ECDynArray;
}
namespace Graphics
{
struct DisplayModeEntry;
}

class IExternalDeviceCaps
{
  public:
    virtual ~IExternalDeviceCaps() = 0;
    virtual unsigned int GetMaxAnisotropy() = 0;
    virtual ECBase::ECDynArray<unsigned int> *GetMultisampleTypes() = 0;
    virtual ECBase::ECDynArray<Graphics::DisplayModeEntry> *GetDisplayModes() = 0;
};
