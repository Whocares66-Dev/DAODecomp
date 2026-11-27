#pragma once
#include "GraphicsStructures/ObjectNode.h"
#include "Math/Vector4f.h"
namespace GraphicsStructures {
class Dependency;
class ObjectNodeEmitterTarget : public GraphicsStructures::ObjectNode {
public:
  virtual /*?*/ int GetKind(
      /* signature not read: see the disassembly */); /* override slot 13, not
                                                         yet matched */
  virtual void
  UpdateWorldTransform(void *a, void *b,
                       void *c);        // override slot 17, matched, 0x00568F70
  virtual void ClearAttachDependency(); // override slot 26, matched, 0x00568F30
  virtual void
  DeleteAttachDependency(); // override slot 27, matched, 0x00568F40
  virtual void GetMemoryFootprint(
      int *a,
      int *b); // override slot 1 of the table at +12, matched, 0x0057B9A0
  void SetFollowObject(Dependency *target);
  __forceinline void UpdateChildren(unsigned count, Math::Vector4f *sc,
                                    Math::Matrix4x4f *inv,
                                    Math::Matrix4x4f *prod) {
    for (unsigned i = 0; i < count; i++) {
      GraphicsStructures::ObjectNode *child = children[i];
      void **slot = (*(void ***)child) + 17;
      void *pv = worldMatrix.InverseScaled((float *)inv, (float *)sc);
      Math::Matrix4x4f *m = Math::Matrix4x4f::Multiply(prod, &modelSpaceMatrix,
                                                       (Math::Matrix4x4f *)pv);
      typedef void(__thiscall * Uwt)(void *, void *, void *, void *);
      ((Uwt)(*slot))(child, &worldMatrix, &unk20, m);
    }
  }
  __forceinline ObjectNodeEmitterTarget(void *owner, void *blueprint)
      : ObjectNode(static_cast<Object *>(owner),
                   static_cast<ObjectNodeBlueprint *>(blueprint)) {
    followDependency = 0;
  }
  static void *__cdecl CreateObjectNodeEmitterTarget(void *mem, void *owner,
                                                     void *blueprint);
  virtual ~ObjectNodeEmitterTarget() {}
  Dependency
      *followDependency; // +0x180 own, 4 files; also: void* followDependency
                         // (used, 1 files), GraphicsStructures::Dependency*
                         // followDependency (structs.csv, 1 files)
};
} // namespace GraphicsStructures
