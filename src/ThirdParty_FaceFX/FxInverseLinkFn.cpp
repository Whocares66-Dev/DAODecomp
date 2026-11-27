#include "OC3Ent/Face/FxClass.h"
#include "OC3Ent/Face/FxInverseLinkFn.h"

namespace Stub {
OC3Ent::Face::FxObject *ReturnZero();
}

namespace OC3Ent {
namespace Face {

extern FxClass *DAT_00C4BD6C;
FxClass *CreateFxLinkFnClass();

extern FxClass *DAT_00C4BD8C;
FxClass *CreateFxInverseLinkFnClass();

// FUNCTION: 0x00A105B0
FxClass *CreateFxInverseLinkFnClass() {
  return new FxClass("FxInverseLinkFn", 0,
                     DAT_00C4BD6C ? DAT_00C4BD6C
                                  : (DAT_00C4BD6C = CreateFxLinkFnClass()),
                     sizeof(FxInverseLinkFn), Stub::ReturnZero);
}

// FUNCTION: 0x00A11250
FxInverseLinkFn::~FxInverseLinkFn() {}

// FUNCTION: 0x00A112D0
FxClass *FxInverseLinkFn::vf00() {
  FxClass *type = DAT_00C4BD8C;
  if (!type)
    DAT_00C4BD8C = type = CreateFxInverseLinkFnClass();
  return type;
}

// FUNCTION: 0x00A112F0
void FxInverseLinkFn::vf04() {
  FxClass *type = DAT_00C4BD8C;
  if (!type)
    DAT_00C4BD8C = type = CreateFxInverseLinkFnClass();
  type->GetCurrentVersion();
}

// FUNCTION: 0x00A11F50
FxInverseLinkFn::FxInverseLinkFn() : description(" y = 1 / x ", -1) {
  FxName linkName("inverse");
  SetName(linkName);
}

// FUNCTION: 0x00A11FF0 OC3Ent::Face::FxInverseLinkFn::`scalar deleting destructor'

} // namespace Face
} // namespace OC3Ent
