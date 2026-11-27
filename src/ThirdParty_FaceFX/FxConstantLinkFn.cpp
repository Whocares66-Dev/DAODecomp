#include "OC3Ent/Face/FxClass.h"
#include "OC3Ent/Face/FxConstantLinkFn.h"

namespace Stub {
OC3Ent::Face::FxObject *ReturnZero();
}

namespace OC3Ent {
namespace Face {

extern FxClass *DAT_00C4BD6C;
FxClass *CreateFxLinkFnClass();

extern FxClass *DAT_00C4BD94;
FxClass *CreateFxConstantLinkFnClass();

// FUNCTION: 0x00A106D0
FxClass *CreateFxConstantLinkFnClass() {
  return new FxClass("FxConstantLinkFn", 0,
                     DAT_00C4BD6C ? DAT_00C4BD6C
                                  : (DAT_00C4BD6C = CreateFxLinkFnClass()),
                     sizeof(FxConstantLinkFn), Stub::ReturnZero);
}

// FUNCTION: 0x00A113E0
FxConstantLinkFn::~FxConstantLinkFn() {}

// FUNCTION: 0x00A11460
FxClass *FxConstantLinkFn::vf00() {
  FxClass *type = DAT_00C4BD94;
  if (!type)
    DAT_00C4BD94 = type = CreateFxConstantLinkFnClass();
  return type;
}

// FUNCTION: 0x00A11480
void FxConstantLinkFn::vf04() {
  FxClass *type = DAT_00C4BD94;
  if (!type)
    DAT_00C4BD94 = type = CreateFxConstantLinkFnClass();
  type->GetCurrentVersion();
}

// FUNCTION: 0x00A120D0
FxConstantLinkFn::FxConstantLinkFn() : description(" y = c ", -1) {
  {
    FxName linkName("constant");
    SetName(linkName);
  }
  {
    Param param = {"c", 1.0f};
    extraParams.PushBack(param);
  }
}

// FUNCTION: 0x00A121A0 OC3Ent::Face::FxConstantLinkFn::`scalar deleting destructor'

} // namespace Face
} // namespace OC3Ent
