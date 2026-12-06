#pragma once

namespace Graphics
{
class IMemoryFootprint
{
  public:
    IMemoryFootprint()
    {
    }
    // Inline and empty in the original: 70 derived destructors store the vftable
    // 0x00AF26D4 themselves. The out-of-line copy 0x00815870 (`mov [ecx],vftable;
    // ret`) is the COMDAT emitted for the constructors' unwind funclets (74 jumps
    // there) and a few template/scalar deleting destructors; it comes with the
    // link (dev/2026-11-24-cluster-IM.md).
    virtual ~IMemoryFootprint()
    {
    }
    virtual void GetMemoryFootprint(int *, int *) = 0;
};
} // namespace Graphics
