#pragma once

namespace ECBase
{
template <class T> class ECDynArray;
}

class DirtyFlaggable
{
  public:
    // inline in the exe (Equipment 0x00798C60 stores the base vftable 0x00B1FB70,
    // clears dirty, calls the registry's push_back 0x006F1340).
    // Defined in DirtyFlaggableInline.h (included after <vector>).
    DirtyFlaggable();
    virtual ~DirtyFlaggable(); // slot 0, 0x00798060
    virtual void vf04()
    {
    }
    static ECBase::ECDynArray<void *> s_registry; // 0x00C348A4
    bool dirty;
};
