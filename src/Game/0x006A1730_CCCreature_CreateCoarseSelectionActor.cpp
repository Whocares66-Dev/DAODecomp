#include <xmmintrin.h>
#include "SEffectsHolder.h"
#ifndef WIN32
#define WIN32
#endif
#define NxMat34 DAO_Excluded_NxMat34
#include <NxMat34.h>
#undef NxMat34
#include "C:/toolchains/physx281/PFiles/NVIDIA Corporation/NVIDIA PhysX SDK/v2.8.1/SDKs/Foundation/include/NxMat34.h"
#include <NxPhysics.h>

namespace std {
class wstring {
public:
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace Math {
class Vector4f {
public:
    float x, y, z, w;
    Vector4f(bool unitW);
    __forceinline Vector4f(float a, float b, float c) : x(a), y(b), z(c) {}
};
}

class Vector3 {
public:
    static float* Zero();
};

namespace Physics {
// The verified RigidBodyPrototype header declares Vector3::Zero as a namespace,
// conflicting with the actual Vector3::Zero() function used here.
class RigidBodyPrototype {
public:
    virtual ~RigidBodyPrototype();
    int pad0[(0x30 - 4) / 4];
    __m128 vec40;
    int unk50;
    unsigned char unk54;
    char pad2[11];
    int unk60;
    void SetName(const std::wstring& n);
};
RigidBodyPrototype* MakeCapsuleBody(float radius, float height, float* pos, const Math::Vector4f& ori);
class PhysicsActor;
PhysicsActor* GetActorOwner(NxActor* obj);
int GetActorRoomId(NxActor* actor);
void SetActorObjectId(NxActor* actor, int objectId);
}

class CAppearance {
public:
    int pad0[0x60 / 4];
    float radius;
};

namespace Physics { class ISimulatable; }
namespace Physics {
class PhysicsActor {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C();
    virtual void vf40(); virtual void vf44(); virtual ISimulatable* GetOwnerSimulatable(); virtual void vf4C();
    virtual void vf50(); virtual void vf54(); virtual void vf58(); virtual void vf5C();
    virtual void vf60(int flags);
    virtual void vf64(); virtual void vf68(); virtual void vf6C();
    virtual NxActor* GetNxActor(int a);
};
}

namespace Physics {
class PhysicsObject {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08();
    virtual PhysicsActor* CreateActor(Physics::RigidBodyPrototype* rb, const std::wstring& s, int flag);
    virtual PhysicsActor* FindActorByName(const std::wstring& s);
};
}



namespace GraphicsStructures { class Object; }
namespace Physics {
class ISimulatable {
public:
    virtual void vf00();
    virtual GraphicsStructures::Object* GetAnimatable();
    virtual void vf08(); virtual void vf0C(); virtual void vf10(); virtual void vf14();
    virtual void vf18(); virtual void vf1C();
    virtual unsigned int GetSimulatableObjectId();
};
}

namespace Graphics {
class IBaseObject {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C();
    virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4C();
    virtual void vf50();
    virtual Physics::ISimulatable* AsSimulatable();
};
}

namespace GraphicsStructures {
class Object {
public:
    char pad0[0x1bc];
    Physics::PhysicsObject* physicsObject;
};
}

class AnimModelLods {
public:
    int pad0;
    Graphics::IBaseObject* currentModel;
};

class AnimBase {
public:
    char pad0[0x18];
    AnimModelLods* modelLods;
};

class CCCreature {
public:
    virtual void vf0(); virtual void vf1(); virtual void vf2(); virtual void vf3();
    virtual void vf4(); virtual void vf5(); virtual void vf6(); virtual void vf7();
    virtual void vf8(); virtual void vf9(); virtual void vf10(); virtual void vf11();
    virtual void vf12(); virtual void vf13(); virtual void vf14(); virtual void vf15();
    virtual void vf16(); virtual void vf17(); virtual void vf18(); virtual void vf19();
    virtual void vf20(); virtual void vf21(); virtual void vf22(); virtual void vf23();
    virtual void vf24(); virtual void vf25(); virtual void vf26(); virtual void vf27();
    virtual void vf28(); virtual void vf29(); virtual void vf30(); virtual void vf31();
    virtual void vf32(); virtual void vf33(); virtual void vf34(); virtual void vf35();
    virtual void vf36(); virtual void vf37(); virtual void vf38(); virtual void vf39();
    virtual void vf40(); virtual void vf41(); virtual void vf42(); virtual void vf43();
    virtual void vf44(); virtual void vf45(); virtual void vf46(); virtual void vf47();
    virtual void vf48(); virtual void vf49(); virtual void vf50(); virtual void vf51();
    virtual void vf52(); virtual void vf53(); virtual void vf54(); virtual void vf55();
    virtual void vf56(); virtual void vf57(); virtual void vf58(); virtual void vf59();
    virtual void vf60(); virtual void vf61(); virtual void vf62(); virtual void vf63();
    virtual void vf64(); virtual void vf65(); virtual void vf66(); virtual void vf67();
    virtual void vf68(); virtual void vf69(); virtual void vf70(); virtual void vf71();
    virtual void vf72(); virtual void vf73(); virtual void vf74(); virtual void vf75();
    virtual void vf76(); virtual void vf77(); virtual void vf78(); virtual void vf79();
    virtual void vf80(); virtual void vf81(); virtual void vf82(); virtual void vf83();
    virtual void vf84(); virtual void vf85(); virtual void vf86(); virtual void vf87();
    virtual void vf88(); virtual void vf89(); virtual void vf90(); virtual void vf91();
    virtual void vf92(); virtual void vf93(); virtual void vf94(); virtual void vf95();
    virtual void vf96(); virtual void vf97(); virtual void vf98(); virtual void vf99();
    virtual void vf100(); virtual void vf101(); virtual void vf102(); virtual void vf103();
    virtual void vf104(); virtual void vf105(); virtual void vf106(); virtual void vf107();
    virtual float GetHeight(bool useAppearance);

    char pad0[0x120 - 0x10];
    __m128 position;
    char pad2[0x7B0 - 0x130];
    CAppearance* appearance;

    void UpdateCoarseSelectionActor();
    void CreateCoarseSelectionActor();
};

// FUNCTION: 0x006A1730
void CCCreature::CreateCoarseSelectionActor()
{
    static const wchar_t s_actorName[] = L"CoarseSelectionActor";
    AnimBase* anim = (AnimBase*)((SEffectsHolder*)((char*)this + 0x70))->GetAnimation();
    if (anim != 0)
    {
        Graphics::IBaseObject* model = anim->modelLods->currentModel;
        if (model != 0)
        {
            Physics::ISimulatable* simulatable = model->AsSimulatable();
            if (simulatable != 0)
            {
                GraphicsStructures::Object* object = simulatable->GetAnimatable();
                if (object != 0)
                {
                    Physics::PhysicsObject* physicsObject = object->physicsObject;
                    if (physicsObject != 0)
                    {
                        bool found = physicsObject->FindActorByName(std::wstring(s_actorName)) != 0;
                        if (!found)
                        {
                            float radius = appearance->radius;
                            Physics::RigidBodyPrototype* rb = Physics::MakeCapsuleBody(radius, GetHeight(false), Vector3::Zero(), Math::Vector4f(true));
                            float h2 = GetHeight(false);
                            __declspec(align(16)) Math::Vector4f offset(0.0f, 0.0f, h2);
                            _mm_store_ps((float*)rb + 16, _mm_add_ps(position, *(__m128*)&offset));
                            if (rb != 0)
                            {
                                { std::wstring name(s_actorName); rb->SetName(name); }
                                { std::wstring name(L"CoarseSelectionActor"); rb->SetName(name); }
                                rb->unk60 = 3;
                                rb->unk50 = 1;
                                rb->unk54 = 0;
                                Physics::PhysicsActor* actor;
                                { std::wstring empty(L""); actor = physicsObject->CreateActor(rb, empty, 0); }
                                delete rb;
                                if (actor != 0)
                                {
                                    unsigned int id = simulatable->GetSimulatableObjectId();
                                    Physics::SetActorObjectId(actor->GetNxActor(0), id);
                                    actor->vf60(0x20000);
                                    Physics::PhysicsActor* owner = Physics::GetActorOwner(actor->GetNxActor(0));
                                    Physics::ISimulatable* ownerSimulatable = owner->GetOwnerSimulatable();
                                    Physics::GetActorRoomId(actor->GetNxActor(0));
                                    if (ownerSimulatable != 0)
                                    {
                                        ownerSimulatable->GetAnimatable();
                                    }
                                    UpdateCoarseSelectionActor();
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}



