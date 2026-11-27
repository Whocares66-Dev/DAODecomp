#include <new>
#include "OC3Ent/Face/FxArchive.h"
#include "OC3Ent/Face/FxBone.h"
#include "OC3Ent/Face/FxClass.h"
#include <string.h>

namespace OC3Ent {
namespace Face {

FxArchive &SerializeVector(FxArchive &arc, float *values);
FxArchive &SerializeQuaternion(FxArchive &arc, float *values);

extern FxClass *DAT_00C4BDA4;
FxClass *CreateFxNamedObjectClass();
FxObject *FUN_00A149D0();

extern FxClass *DAT_00C4BDB4;
FxClass *CreateFxBoneClass();

// FUNCTION: 0x00A148D0
inline FxBone::FxBone() {
  static_cast<volatile float &>(field8[0]) = 0.0f;
  field8[1] = 0.0f;
  field8[2] = 0.0f;
  field14[0] = 1.0f;
  field14[1] = 0.0f;
  field14[2] = 0.0f;
  field14[3] = 0.0f;
  field24[0] = 0.0f;
  field24[1] = 0.0f;
  field24[2] = 0.0f;
}

// FUNCTION: 0x00A14910
FxBone::FxBone(const FxName &name, const float *translation,
               const float *rotation, const float *scale)
    : FxNamedObject(name) {
  memcpy(field8, translation, sizeof(field8));
  memcpy(field14, rotation, sizeof(field14));
  memcpy(field24, scale, sizeof(field24));
}

// FUNCTION: 0x00A14970
FxBone::~FxBone() {}

// FUNCTION: 0x00A14980
void FxBone::Serialize(FxArchive &arc) {
  FxNamedObject::Serialize(arc);
  arc.FUN_00A0F520("FxBone", 0, 0);
  SerializeVector(SerializeQuaternion(SerializeVector(arc, field8), field14),
                  field24);
}

// Allocates and initializes a bone.
// FUNCTION: 0x00A149D0
FxObject *FUN_00A149D0() { return new FxBone; }

// FUNCTION: 0x00A14A50
FxClass *CreateFxBoneClass() {
  return new FxClass("FxBone", 0,
                     DAT_00C4BDA4 ? DAT_00C4BDA4
                                  : (DAT_00C4BDA4 = CreateFxNamedObjectClass()),
                     sizeof(FxBone), FUN_00A149D0);
}

// FUNCTION: 0x00A14B10
FxClass *FxBone::vf00() {
  FxClass *type = DAT_00C4BDB4;
  if (!type)
    DAT_00C4BDB4 = type = CreateFxBoneClass();
  return type;
}

// FUNCTION: 0x00A14B30
void FxBone::vf04() {
  FxClass *type = DAT_00C4BDB4;
  if (!type)
    DAT_00C4BDB4 = type = CreateFxBoneClass();
  type->GetCurrentVersion();
}

// FUNCTION: 0x00A14B50
FxBone::FxBone(const FxBone &other) : FxNamedObject(other) {
  memcpy(field8, other.field8, sizeof(field8));
  memcpy(field14, other.field14, sizeof(field14));
  memcpy(field24, other.field24, sizeof(field24));
}

// FUNCTION: 0x00A1C510
FxArchive &SerializeQuaternion(FxArchive &arc, float *values) {
  return arc.FUN_00A0E3C0(values[0])
      .FUN_00A0E3C0(values[1])
      .FUN_00A0E3C0(values[2])
      .FUN_00A0E3C0(values[3]);
}

// FUNCTION: 0x00A1C540
FxArchive &SerializeVector(FxArchive &arc, float *values) {
  return arc.FUN_00A0E3C0(values[0]).FUN_00A0E3C0(values[1]).FUN_00A0E3C0(
      values[2]);
}

} // namespace Face
} // namespace OC3Ent
