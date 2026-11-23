#include <xmmintrin.h>
#include "Physics/ISimulatable.h"

// PhysicsObject describes only the fields it reads in a body prototype.
#define wstring PhysicsObjectWideString
#define RigidBodyPrototype PhysicsObjectBodyView
#include "Physics/PhysicsObject.h"
#undef RigidBodyPrototype
#undef wstring

// Keep the prototype header's container and footprint declarations local
// to its layout. Its Zero namespace holds the backing data for Vector3::Zero().
#define vector PrototypeVector
namespace PrototypeGraphics { using ::Graphics::IMemoryFootprint; }
#define Graphics PrototypeGraphics
#define ECBase PrototypeECBase
#define ShapePrototype BodyShapePrototype
#define Vector3 Vector3Storage
#include "Physics/RigidBodyPrototype.h"
#undef Vector3
#undef ShapePrototype
#undef ECBase
#undef Graphics
#undef vector

#define std EffectsContainers
#include "SEffectsHolder.h"
#undef std

class Vector3 {
public:
    static float* Zero();
};

template<class Result, class Object>
__forceinline Result GetVirtualValue(Object* object, unsigned slot)
{
    typedef Result (__thiscall *Method)(Object*);
    return reinterpret_cast<Method**>(object)[0][slot](object);
}
namespace Math {
class Vector4f {
public:
    float x, y, z, w;
    Vector4f(bool unitW);
    __forceinline Vector4f(float a, float b, float c) : x(a), y(b), z(c) {}
};
}

namespace Physics {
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

namespace GraphicsStructures { class Object; }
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
                GraphicsStructures::Object* object = GetVirtualValue<GraphicsStructures::Object*>(simulatable, 1);
                if (object != 0)
                {
                    Physics::PhysicsObject* physicsObject = object->physicsObject;
                    if (physicsObject != 0)
                    {
                        bool found = physicsObject->FindActorByLooseName(reinterpret_cast<const ECBase::ECString&>(static_cast<const std::wstring&>(std::wstring(s_actorName)))) != 0;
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
                                rb->tail.i60 = 3;
                                rb->tail.i50 = 1;
                                rb->tail.b54 = 0;
                                Physics::PhysicsActor* actor;
                                { std::wstring empty(L""); actor = physicsObject->CreateActor(reinterpret_cast<Physics::PhysicsObjectBodyView*>(rb), reinterpret_cast<int>(&empty), false); }
                                delete rb;
                                if (actor != 0)
                                {
                                    unsigned int id = GetVirtualValue<unsigned int>(simulatable, 8);
                                    Physics::SetActorObjectId(actor->vf70(0), id);
                                    typedef void (__thiscall *SetMask)(Physics::PhysicsActor*, int);
                                    reinterpret_cast<SetMask**>(actor)[0][24](actor, 0x20000);
                                    Physics::PhysicsActor* owner = Physics::GetActorOwner(actor->vf70(0));
                                    Physics::ISimulatable* ownerSimulatable = GetVirtualValue<Physics::ISimulatable*>(owner, 18);
                                    Physics::GetActorRoomId(actor->vf70(0));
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



