#pragma once
#define NOMINMAX
#include <windows.h>
#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>
#include <Multithreading/Mutex.h>
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace ECBase {
template<class T> class ECDynArray { public:
 T* first; T* last; T* end; static T s_default;
 __forceinline unsigned size() const { return first == 0 ? 0 : (unsigned)(last-first); }
 __forceinline T& at(unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; }
 __forceinline T& operator[](unsigned i) { if (i < size()) return at(i); return s_default; }
 void DeleteAll(bool);
};
}
namespace std { template<class T> struct vector {
 int pad[4]; vector(int); void _Tidy() throw(); ~vector() { _Tidy(); }
 void push_back(const T&); void VectorRemoveValue(void**);
}; }
namespace Physics {
class PhysicsWorld; class PhysicsScene;
class IPhysicsWorld { public:
 virtual ~IPhysicsWorld() {}
 virtual void BeginUpdate() = 0;
 virtual void UpdateScene(void*) = 0;
 virtual PhysicsScene* CreateScene(int) = 0;
 virtual void vfunction5(void*, void*) = 0;
 virtual void vfunction6(void*, void*) = 0;
 virtual void ReleaseScene(IPhysicsWorld*) = 0;
 virtual void UpdateDebugLines(void*) = 0;
 virtual void AddImpulseToAllActors(unsigned int, float*, float*) = 0;
 virtual void AddRadialImpulse() = 0;
};
class PhysicsScene { public:
 int unk0; Multithreading::Mutex mutex; char pad[0x19c - 4 - sizeof(Multithreading::Mutex)];
 PhysicsScene(void*, PhysicsWorld*, int);
 void Simulate(); void FetchResults(); void AddImpulseToAllActors(float*, float*);
};
class PhysicsWorld : public IPhysicsWorld { public:
 PhysicsWorld(void*); virtual ~PhysicsWorld();
 virtual void BeginUpdate(); virtual void UpdateScene(void*);
 virtual PhysicsScene* CreateScene(int); virtual void vfunction5(void*, void*);
 virtual void vfunction6(void*, void*); virtual void ReleaseScene(IPhysicsWorld*);
 virtual void UpdateDebugLines(void*); virtual void AddImpulseToAllActors(unsigned int, float*, float*);
 virtual void AddRadialImpulse();
 void StepScene(PhysicsScene*);
 std::vector<void*> PhysicsWorld_data;
 int unk14; int unk18; bool unk1C; NxPhysicsSDK* unk20;
};
}
