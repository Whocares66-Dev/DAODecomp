#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>
extern "C" void __cdecl _invalid_parameter_noinfo(void);
namespace ECBase {
template<class T> class ECDynArray {
public:
    T* first;
    T* last;
    T* end;
    static T s_default;
    __forceinline unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    __forceinline T& at(unsigned int i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return *(first + i);
    }
    __forceinline T& operator[](unsigned int i) {
        if (i < size()) return at(i);
        return s_default;
    }
};
}
namespace Physics {
extern unsigned int s_randomSeed;
class PhysicsActor;
float* __stdcall GetRandomPointInShape(float* out, NxShape* shape);
typedef float* (__thiscall *ShapeSampler)(PhysicsActor*, float*, NxShape*);
class PhysicsActor {
public:
    float* GetRandomPointInside(float* out);
    int pad0[4];
    ECBase::ECDynArray<NxActor*> actors;
};
}
// FUNCTION: 0x0081E970
float* Physics::PhysicsActor::GetRandomPointInside(float* out) {
    unsigned int count = actors.size();
    s_randomSeed = s_randomSeed * 0x343fd + 0x269ec3;
    unsigned int r = ((s_randomSeed >> 16) & 0x7fff) % count;
    NxActor* __restrict obj = actors[r];
    unsigned int n = obj->getNbShapes();
    unsigned int seed = s_randomSeed * 0x343fd + 0x269ec3;
    s_randomSeed = seed;
    unsigned int shapeIndex = ((seed >> 16) & 0x7fff) % n;
    reinterpret_cast<ShapeSampler>(&GetRandomPointInShape)(this, out, obj->getShapes()[shapeIndex]);
    return out;
}
