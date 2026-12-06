#pragma once

namespace Fesl
{

class AssociationManagerParametersImpl;

// Abstract base of AssociationManagerParametersImpl, vftable 0x00AE1890. The
// destructor is the only concrete slot.
class AssociationManagerParameters
{
  public:
    AssociationManagerParameters()
    {
    }
    virtual void FUN_00423F30(unsigned bit, bool enabled) = 0;
    virtual bool FUN_00423F60(unsigned bit) = 0;
    virtual AssociationManagerParametersImpl *FUN_00423F80(unsigned bit, bool enabled) = 0;
    virtual bool FUN_00423FB0(int bit) const = 0;
    virtual ~AssociationManagerParameters()
    {
    } // 0x0041CBF0 (scalar deleting)
};

typedef char FeslUnknown_0041CBF0_size[sizeof(AssociationManagerParameters) == 4 ? 1 : -1];

} // namespace Fesl
