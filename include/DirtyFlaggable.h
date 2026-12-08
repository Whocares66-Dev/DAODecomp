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
    // Inline members called on the derived item locations: the exe adjusts to this base with a plain add and no
    // null test (CCParty::UpdateMemberGuiStats 0x0062FD60: `add eax,0x48; mov byte ptr [eax+4],0`;
    // CCPlaceable::Update 0x0074DA40: `add ecx,0x48; cmp byte ptr [ecx+4],0; ... jmp [vftable+4]`).
    void ClearDirty()
    {
        dirty = false;
    }
    void UpdateIfDirty()
    {
        if (dirty)
            vf04();
    }
    bool dirty;
};
