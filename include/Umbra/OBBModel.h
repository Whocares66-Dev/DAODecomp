#pragma once
// Umbra::OBBModel: a class of umbra.dll, imported by the exe (no code or layout
// here). The one member the exe calls is an import thunk (0x00A1C726, import
// slot 0x00ADA7DC):
//   ?create@OBBModel@Umbra@@SAPAV12@ABVVector3@2@0@Z   static OBBModel*
//   create(const Vector3&, const Vector3&)
// Object::create takes a `Model*` (?create@Object@Umbra@@SAPAV12@PAVModel@2@@Z,
// thunk 0x00A1C756); OBBModel derives from Model (which derives from
// ReferenceCount). Opaque: no member, size or vftable is visible.
#include "Umbra/Model.h"

namespace Umbra
{
class Vector3;

class OBBModel : public Model
{
  public:
    static OBBModel *create(const Vector3 &center,
                            const Vector3 &halfExtents); // 0x00A1C726 (imported)
};
} // namespace Umbra
