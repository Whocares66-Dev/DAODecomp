#pragma once
// Umbra::SphereModel: a class of umbra.dll, imported by the exe (no code or
// layout here). The one member the exe calls is an import thunk (0x00A1C73E,
// import slot 0x00ADA764):
//   ?create@SphereModel@Umbra@@SAPAV12@ABVVector3@2@M@Z   static SphereModel*
//   create(const Vector3&, float)
// Object::create takes a `Model*`; SphereModel derives from Model (which
// derives from ReferenceCount). Opaque: no member, size or vftable is visible.
#include "Umbra/Model.h"

namespace Umbra
{
class Vector3;

class SphereModel : public Model
{
  public:
    static SphereModel *create(const Vector3 &center,
                               float radius); // 0x00A1C73E (imported)
};
} // namespace Umbra
