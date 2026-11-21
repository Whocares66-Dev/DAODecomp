#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>
namespace std { template<class T> struct vector { void* first; void* last; void* end; void push_back(const T&); }; }
struct Vec3 { float x,y,z; };
class PhysicsObject;
struct ContactRecord { void* a; void* b; NxVec3 point; NxVec3 normal; };
namespace Stub { bool __stdcall ReturnTrue_8(NxContactPair&, NxU32) { volatile int x = 1; return x != 0; } }
namespace Physics {
void* __cdecl GetActorOwner(PhysicsObject*);
NxVec3 ToNxVec3(const Vec3&);
class PhysicsContactReport : public NxUserContactReport {
public:
 virtual void onContactNotify(NxContactPair&, NxU32);
 virtual ~PhysicsContactReport();
 std::vector<ContactRecord> contacts;
};
}
// FUNCTION: 0x0083A170
void Physics::PhysicsContactReport::onContactNotify(NxContactPair& pair, NxU32 events) {
 if (!Stub::ReturnTrue_8(pair, events)) return;
 NxContactStreamIterator it(pair.stream);
 while (it.goNextPair()) {
  while (it.goNextPatch()) {
   ContactRecord rec;
   rec.normal = ToNxVec3((const Vec3&)it.getPatchNormal());
   while (it.goNextPoint()) {
    rec.a = GetActorOwner((PhysicsObject*)pair.actors[0]);
    rec.b = GetActorOwner((PhysicsObject*)pair.actors[1]);
    rec.point = ToNxVec3((const Vec3&)it.getPoint());
    contacts.push_back(rec);
   }
  }
 }
}

