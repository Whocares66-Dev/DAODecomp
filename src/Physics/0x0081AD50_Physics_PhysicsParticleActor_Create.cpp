// best attempt, score 4 (0 = match), GPT-6.1 Sol (Codex): NAME: 0x0081A7E0 Physics::ReleaseActorDescShapes cannot be right because this is the implicit destructor of the real SDK NxActorDesc_Template<Physics::PhysicsAllocator>, passed ECX=&desc and emitted for both normal and EH cleanup; the existing matched callee source incorrectly declares class Physics although Physics is a namespace. Score 4: all 1315 function bytes match, zero differing bytes, sole failure is this name. Direct empty() short circuit fixes sar/je ordering; inline CreateParticleShape helper containing the out local plus prototype selection gives exact stack reuse and velocity spills without unions or volatile hacks; inline PhysicsScene::Lock fixes eax/lea. Earlier union experiment also reached zero bytes, replaced by clean helper. Includes verified IMemoryFootprint base. PhysX include workaround retained because include/NxMat34.h shadows the SDK header. Stopped under AGENTS.md exact-byte/name-only rule; address library needs destructor correction, no further byte tuning required.
#ifndef WIN32
#define WIN32
#endif
// Suppress the repository stand-in before including the real PhysX SDK type.
#define NxMat34 UnusedNxMat34
#include <NxMat34.h>
#undef NxMat34
#include <Nxp.h>
#undef NX_USE_FLUID_API
#define NX_USE_FLUID_API 0
#include <NxPhysics.h>
#include <NxUserAllocator.h>
#include <xmmintrin.h>
#include <string.h>
#include "Multithreading/Mutex.h"
#include "Graphics/IMemoryFootprint.h"
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
class string { public: int pad; union { struct { int a,b,c,d; } buf; char* ptr; }; unsigned size, capacity; ~string() { if(capacity >= 16) operator delete(ptr); capacity=15; size=0; *(char*)&buf=0; } const char* c_str() const { return capacity >= 16 ? ptr : (const char*)&buf; } };
class wstring { public: char pad[20]; unsigned size; int rest; string FUN_004C3AE0(); };
template<class T> class vector { public: char pad[8]; T* first; T* last; T* end; static T s_default; unsigned size() const { return first ? last-first : 0; } bool empty() const { return first == 0 || last-first == 0; } T& operator[](unsigned i) { if(i>=size()) _invalid_parameter_noinfo(); return first[i]; } };
}
namespace Math { namespace Matrix4x4f { float* __cdecl FromTranslation(float*,float*); } }
namespace Physics {
class PhysicsAllocator : public NxUserAllocator { public: virtual void* malloc(size_t); virtual void* malloc(size_t,NxMemoryType); virtual void* mallocDEBUG(size_t,const char*,int); virtual void* mallocDEBUG(size_t,const char*,int,const char*,NxMemoryType); virtual void* realloc(void*,size_t); virtual void free(void*); };
class ShapePrototype;
class BodyPrototype { public: std::vector<ShapePrototype*> shapes; char pad10[0x3c]; int mode; char pad54[4]; float density; char pad5c[8]; std::wstring name; std::wstring* GetName(); };
class PhysicsScene { public: char pad0[4]; Multithreading::Mutex mutex; NxScene* scene; __forceinline void Lock(int time) { mutex.Lock(time); } };
class PhysicsManager { public: virtual void vf0(); virtual void vf4(); virtual void Lock(int); virtual void Unlock(); static PhysicsManager* Get(); };
class PhysicsObject;
void __cdecl SetActorOwner(PhysicsObject*,void*);
NxMat34 __cdecl ToNxMat34(const float*);
class PhysicsParticleActor : public Graphics::IMemoryFootprint { public: PhysicsScene* unk4; NxActor* unk8; int unkC; int unk10; void* unk14; bool CreateShapeDesc(void**,ShapePrototype*); bool Create(float*,float*,float,BodyPrototype*,void*,int); };
}
namespace Physics {
// Confining the out parameter to this helper lets its stack slot be reused.
__forceinline NxShapeDesc* CreateParticleShape(PhysicsParticleActor* actor, BodyPrototype* prototype)
{
    NxShapeDesc* shape = 0;
    actor->CreateShapeDesc((void**)&shape,
        *(!prototype->shapes.empty() ? &prototype->shapes[0]
                                    : &std::vector<ShapePrototype*>::s_default));
    return shape;
}
}
// FUNCTION: 0x0081AD50
bool Physics::PhysicsParticleActor::Create(float* position, float* velocity, float kinematicTest, BodyPrototype* prototype, void* owner, int group)
{
    unk14 = owner;
    int mode = prototype->mode;
    unkC = mode;
    NxActorDesc_Template<PhysicsAllocator> desc;
    NxShapeDesc* shape = CreateParticleShape(this,prototype);
    desc.shapes.pushBack(shape);
    NxBodyDesc body;
    desc.body = &body;
    desc.density = prototype->density;
    if(desc.density == 0.0f) desc.density = 0.000001f;
    __declspec(align(16)) struct { float a,b,c,d,e,f,g,h,i,j,k,l,m,n,o,p; } matrix;
    Math::Matrix4x4f::FromTranslation((float*)&matrix,position);
    desc.globalPose = ToNxMat34((float*)&matrix);
    desc.group = (NxActorGroup)group;
    unk10 = group;
    int nameSize = prototype->GetName()->size;
    if(nameSize > 0) {
        desc.name = new char[nameSize + 1];
        if(desc.name) { strcpy((char*)desc.name, prototype->GetName()->FUN_004C3AE0().c_str()); }
    }
    unk4->Lock(-1);
    PhysicsManager::Get()->Lock(1);
    unk8 = unk4->scene->createActor(desc);
    if(shape) delete shape;
    SetActorOwner((PhysicsObject*)unk8,this);
    NxVec3 v(velocity[0],velocity[1],velocity[2]);
    unk8->setLinearVelocity(v);
    if(kinematicTest <= 0.0f) unk8->raiseBodyFlag((NxBodyFlag)1);
    PhysicsScene* scene = unk4;
    PhysicsManager::Get()->Unlock();
    scene->mutex.Unlock();
    return true;
}
