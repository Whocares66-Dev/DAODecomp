#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>
struct Vec3 { float x,y,z; };
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace ECBase {
template<class T> class ECDynArray {
public:
    T* first; T* last;
    static T s_default;
    __forceinline unsigned size() const { if (first == 0) return 0; return (unsigned)(last-first); }
    __forceinline T& at(unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return *(first + i); }
    __forceinline T& operator[](unsigned i) { if (i < size()) return at(i); return s_default; }
};
}
namespace Physics {
class PhysicsScene { public: void SetActorGlobalPosition(NxActor*, const NxVec3&); };
NxVec3 ToNxVec3(const Vec3&);
class PhysicsActor {
public: void SetGlobalPosition(const Vec3& pos);
private: int pad0[2]; PhysicsScene* scene; int pad0c; ECBase::ECDynArray<NxActor*> actors;
};
}
// FUNCTION: 0x0081E780
void Physics::PhysicsActor::SetGlobalPosition(const Vec3& pos) {
    NxVec3 v = ToNxVec3(pos);
    for (unsigned i = 0; i < actors.size(); ++i) { scene->SetActorGlobalPosition(actors[i], v); }
}





