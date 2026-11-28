#pragma once
#include "IExternalDeviceCaps.h"
#include "ECBase/ECDynArray.h"

namespace Graphics
{
struct DisplayModeEntry
{
    unsigned int width;
    unsigned int height;
    unsigned int refreshRate;
};
} // namespace Graphics

// The caps destructor calls both out-of-line vector specializations.
template <> __declspec(nothrow) void std::vector<unsigned int>::_Tidy();
template <> __declspec(nothrow) void std::vector<Graphics::DisplayModeEntry>::_Tidy();

namespace Graphics
{
class ExternalDeviceCaps : public IExternalDeviceCaps
{
  public:
    virtual ~ExternalDeviceCaps()
    {
    }
    virtual unsigned int GetMaxAnisotropy()
    {
        return maxAnisotropy;
    }
    virtual ECBase::ECDynArray<unsigned int> *GetMultisampleTypes()
    {
        return &multisampleTypes;
    }
    virtual ECBase::ECDynArray<DisplayModeEntry> *GetDisplayModes()
    {
        return &displayModes;
    }
    ExternalDeviceCaps();
    ECBase::ECDynArray<unsigned int> multisampleTypes;
    ECBase::ECDynArray<DisplayModeEntry> displayModes;
    unsigned int maxAnisotropy;
};
} // namespace Graphics
