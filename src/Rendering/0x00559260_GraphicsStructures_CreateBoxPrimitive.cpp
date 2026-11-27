#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
#include <xmmintrin.h>
#include "Multithreading/SynchSafePointer.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "Math/Vector3f.h"
#include "Math/Vector4f.h"
#include "Math/VectorUA4f.h"
#include "Physics/ShapePrototype.h"
#include "Physics/RigidBodyPrototype.h"
#include "GraphicsStructures/ObjectBlueprint.h"
#include "GraphicsStructures/ObjectNodeBlueprint.h"
#include "GraphicsStructures/ObjectNode.h"
#include "GraphicsStructures/Object.h"

namespace Physics {
RigidBodyPrototype* __cdecl MakeBoxBodyPrototype(const Vector3f* halfExtents, const Vector3f* position, const Math::VectorUA4f* rotation);
}
namespace GraphicsStructures {
Multithreading::SynchSafePointer<ObjectBlueprint> __cdecl CreateBoxMesh();
const wchar_t* __cdecl GetPrimitiveMaterial(bool wireframe, bool noDepth, bool text);
void __cdecl SetNodeTreeMaterialName(ObjectNodeBlueprint* node, const ECBase::ECString& name);
void __cdecl SetColor(void* object8, void* color);
void __cdecl SetScreenSpace(void* object8, bool screenSpace);
void __cdecl SetPrimitiveMaterial(void* object8, bool wireframe, bool depthFlag);
void* __cdecl CreateBoxPrimitive(const Math::Vector4f* corner, const Math::Vector4f* size, bool physics, int ownerId, bool flagA, bool flagB, float lifetime);
}
extern bool g_primitiveMaterialNoD, g_primitiveMaterialW, g_primitiveMaterialText;
extern Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint> g_primitiveBoxMesh;
extern Math::VectorUA4f g_primitiveColor;

// half of a vector's x, y and z, each rounded to float
__forceinline Vector3f HalfOf(__m128 v)
{
    float* p = (float*)&v;
    float a = p[0] * 0.5;
    float b = p[1] * 0.5;
    float c = p[2] * 0.5;
    Vector3f r;
    r.x = a;
    r.y = b;
    r.z = c;
    return r;
}

__forceinline void __fastcall SetShapeOwner(Physics::ShapePrototype* shape, int owner)
{
    shape->collisionMask = owner;
}
struct ShapeRange {
    Physics::ShapePrototype** first;
    Physics::ShapePrototype** last;
};
__forceinline ShapeRange GetShapes(ECBase::ECDynArray<Physics::ShapePrototype*>* shapes)
{
    Physics::ShapePrototype** first;
    Physics::ShapePrototype** last;
    shapes->GetRange(&first, &last);
    ShapeRange result = {first, last};
    return result;
}

// FUNCTION: 0x00559260
void* __cdecl GraphicsStructures::CreateBoxPrimitive(const Math::Vector4f* corner, const Math::Vector4f* size, bool physics, int ownerId, bool flagA, bool flagB, float lifetime)
{
    Object* obj;
    const Math::Vector4f* __restrict lc = corner;
    const Math::Vector4f* __restrict ls = size;
    if (physics) {
        __m128 diff = _mm_sub_ps(_mm_load_ps(&ls->x), lc->v);
        Physics::RigidBodyPrototype* rb = Physics::MakeBoxBodyPrototype(
            &HalfOf(diff), &HalfOf(diff), &Math::VectorUA4f(true));
        rb->unk58 = lifetime;
        rb->unk50 = (flagB == false);
        rb->unk54 = flagA;
        rb->SetName(L"CubePrimitive");
        ECBase::ECDynArray<Physics::ShapePrototype*> shapes(rb->shapes);
        ShapeRange range = GetShapes(&shapes);
        for (Physics::ShapePrototype** p = range.first; p != range.last; ++p)
            SetShapeOwner(*p, ownerId);
        Multithreading::SynchSafePointer<ObjectBlueprint> mesh = CreateBoxMesh();
        mesh.Get()->rootNodeBlueprint->physicsDescription = (PhysicsDescription*)rb;
        ECBase::ECString matName(GetPrimitiveMaterial(g_primitiveMaterialW, g_primitiveMaterialNoD, false));
        SetNodeTreeMaterialName(mesh.Get()->rootNodeBlueprint, matName);
        obj = mesh.Get()->Instantiate(L"BoxPhysics", -1, -1, 0,
            ECBase::ECDynArray<Multithreading::SynchSafePointer<ObjectBlueprint> >(0));
    } else {
        obj = g_primitiveBoxMesh.Get()->Instantiate(L"Box", -1, -1, 0,
            ECBase::ECDynArray<Multithreading::SynchSafePointer<ObjectBlueprint> >(0));
    }
    obj->rootNode->localScale.v = _mm_sub_ps(_mm_load_ps(&size->x), corner->v);
    obj->rootNode->restTranslation.v = _mm_load_ps(&corner->x);
    void* iface = static_cast<Graphics::IBaseObject*>(obj);
    SetColor(iface, &g_primitiveColor);
    SetScreenSpace(iface, g_primitiveMaterialText);
    SetPrimitiveMaterial(iface, g_primitiveMaterialW, g_primitiveMaterialNoD);
    return iface;
}
