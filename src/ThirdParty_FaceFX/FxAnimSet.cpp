#include "OC3Ent/Face/FxClass.h"
#include <new>
#include "OC3Ent/Face/FxAnimSet.h"
#include "OC3Ent/Face/FxArchive.h"

namespace OC3Ent {
namespace Face {

extern FxClass *DAT_00C4BD4C;
extern FxClass *DAT_00C4BDA4;
FxClass *FUN_00A12DC0();

// FUNCTION: 0x00A0B560
FxAnimSet::FxAnimSet() {}

// FUNCTION: 0x00A0B5D0
FxAnimSet::~FxAnimSet() {}

// FUNCTION: 0x00A0B640
void FxAnimSet::Serialize(FxArchive &arc) {
  FxNamedObject::Serialize(arc);
  arc.FUN_00A0F520("FxAnimSet", 0, 0);
  arc << owningActorName << animGroup;
}

// FUNCTION: 0x00A0B680
FxObject *FUN_00A0B680() { return new FxAnimSet; }

// FUNCTION: 0x00A0B6F0
FxClass *FUN_00A0B6F0() {
  return new FxClass("FxAnimSet", 0,
                     DAT_00C4BDA4 ? DAT_00C4BDA4
                                  : (DAT_00C4BDA4 = FUN_00A12DC0()),
                     sizeof(FxAnimSet), FUN_00A0B680);
}

// FUNCTION: 0x00A0B780 OC3Ent::Face::FxAnimSet::`scalar deleting destructor'

// FUNCTION: 0x00A0B7A0
FxClass *FxAnimSet::vf00() {
  FxClass *type = DAT_00C4BD4C;
  if (!type)
    DAT_00C4BD4C = type = FUN_00A0B6F0();
  return type;
}

// FUNCTION: 0x00A0B7C0
void FxAnimSet::vf04() {
  FxClass *type = DAT_00C4BD4C;
  if (!type)
    DAT_00C4BD4C = type = FUN_00A0B6F0();
  type->GetCurrentVersion();
}

} // namespace Face
} // namespace OC3Ent
