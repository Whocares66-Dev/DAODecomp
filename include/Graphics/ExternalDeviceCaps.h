#pragma once
#include "IExternalDeviceCaps.h"
#include "../ECBase/ECDynArray.h"
// both arrays' _Tidy are out of line in the exe (the caps destructor calls
// them)
template <> __declspec(nothrow) void std::vector<void *>::_Tidy();
template <> __declspec(nothrow) void std::vector<unsigned int>::_Tidy();

namespace Graphics
{
class ExternalDeviceCaps : public IExternalDeviceCaps
{
  public:
    virtual ~ExternalDeviceCaps()
    {
    }
    virtual int GetTechnique()
    {
        return unk24;
    }
    virtual void *vf08()
    {
        return &multisampleTypes;
    }
    virtual int *GetValuePointer()
    {
        return reinterpret_cast<int *>(&displayModes);
    }
    int vf04()
    {
        return GetTechnique();
    }
    void *vf0C()
    {
        return &displayModes;
    }
    ExternalDeviceCaps();
    ECBase::ECDynArray<unsigned int> multisampleTypes;
    ECBase::ECDynArray<void *> displayModes;
    int unk24;
};
} // namespace Graphics
