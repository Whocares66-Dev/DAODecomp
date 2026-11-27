#pragma once

namespace Fesl {

class AssociationManagerParameters;

// Abstract base of AssociationManagerParameters, vftable 0x00AE1890. The
// destructor is the only concrete slot.
class FeslUnknown_0041CBF0 {
public:
  virtual void FUN_00423F30(unsigned bit, bool enabled) = 0;
  virtual bool FUN_00423F60(unsigned bit) = 0;
  virtual AssociationManagerParameters *FUN_00423F80(unsigned bit,
                                                     bool enabled) = 0;
  virtual bool FUN_00423FB0(int bit) const = 0;
  virtual ~FeslUnknown_0041CBF0(); // 0x0041CBF0 (scalar deleting)
};

typedef char
    FeslUnknown_0041CBF0_size[sizeof(FeslUnknown_0041CBF0) == 4 ? 1 : -1];

} // namespace Fesl
