#include "ECBase/ECDynArray.h"
#define NOMINMAX


#include "ECBase/ECString.h"


#ifndef WIN32
#define WIN32
#endif

class NxShape;
extern "C" void __cdecl _invalid_parameter_noinfo();
class Physics { public:
 class PhysicsActor { public: int pad0[0x4c/4]; ECBase::ECDynArray<NxShape*> v4C; struct ShapeRef { NxShape* ptr; ShapeRef(NxShape* p):ptr(p){} }; ShapeRef FindShapeByName(const ECBase::ECString& name); };
 ECBase::ECString& GetShapeName(ECBase::ECString*);
};
// FUNCTION: 0x0081EBB0
Physics::PhysicsActor::ShapeRef Physics::PhysicsActor::FindShapeByName(const ECBase::ECString& name) {
 ECBase::ECString s;
 if (name.size() > 0) {
  for (NxShape** it=v4C.Begin(); it!=v4C.End(); ++it) {
   if (((Physics*)it)->GetShapeName(&s) == name) return ShapeRef(*it);
  }
 }
 return ShapeRef(0);
}
