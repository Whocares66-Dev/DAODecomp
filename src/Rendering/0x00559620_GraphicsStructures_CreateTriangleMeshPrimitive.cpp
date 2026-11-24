#include <new>
// Reuse the float conversion from the matched driver color packer.
namespace
{
#include <../src/Rendering/0x008699F0_D3DDriver_D3DGraphicsDriver_PackColor.cpp>
}
#include "Multithreading/SynchSafePointer.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
// out of line in the exe (0x0063D330)
template <> void std::vector<unsigned>::resize(unsigned);
#include "Physics/MeshShapePrototype.h"
#include "Physics/RigidBodyPrototype.h"
#include "Physics/MemoryStream.h"
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace Graphics
{
class MaterialState;
}
namespace Eclipse
{
class IGraphicsInternal
{
  public:
    void RegisterObject(unsigned int);
};
} // namespace Eclipse
namespace Physics
{
class PhysicsManager
{
  public:
    virtual void f0();
    virtual void f4();
    virtual void f8();
    virtual void fc();
    virtual void f10();
    virtual void f14();
    virtual void f18();
    virtual void f1c();
    virtual void f20();
    virtual void CookTriangleMesh(MeshShapePrototype *, MeshShapeData *);
    static PhysicsManager *Get();
};
} // namespace Physics
namespace GraphicsStructures
{
class ObjectBlueprint;
}
// the vector's first element or 0, with the checked iterator's tests inline (the exe's code)
template <class V> __forceinline typename V::value_type *PrimitiveData(V *v)
{
    if (v->size() > 0)
        return &*v->begin();
    return 0;
}
namespace GraphicsStructures
{
struct Vec3
{
    float x, y, z;
};
class ObjectNodeMeshBlueprint
{
  public:
    char pad[0x11c];
    Physics::RigidBodyPrototype *body;
};
class ObjectBlueprint
{
  public:
    char pad[0x44];
    ObjectNodeMeshBlueprint *node;
    void *Instantiate(
        const ECBase::ECString &, int, int, int,
        const ECBase::ECDynArray<Multithreading::SynchSafePointer<Graphics::MaterialState>> &);
};
extern int s_primitiveTopologies[];
extern float s_primitivePointSize;
Multithreading::SynchSafePointer<ObjectBlueprint> __cdecl BuildPrimitiveBlueprint(int, Vec3 *,
                                                                                  float *, int,
                                                                                  unsigned short *,
                                                                                  int);
void __cdecl SetColor(void *, void *);
void __cdecl SetScreenSpace(void *, bool);
void __cdecl SetPointSize(void *, float);
void __cdecl SetPrimitiveMaterial(void *, bool, bool);
void *__cdecl CreateTriangleMeshPrimitive(int, std::vector<float> *, std::vector<unsigned> *, bool);
} // namespace GraphicsStructures
extern bool g_primitiveMaterialText, g_primitiveMaterialW, g_primitiveMaterialNoD;
extern float g_primitiveColor[4];
// FUNCTION: 0x00559620
void *__cdecl GraphicsStructures::CreateTriangleMeshPrimitive(int primitiveType,
                                                              std::vector<float> *pointVector,
                                                              std::vector<unsigned> *colourVector,
                                                              bool physics)
{
    std::vector<float>* points = pointVector;
    ECBase::ECDynArray<unsigned>* colours = static_cast<ECBase::ECDynArray<unsigned>*>(colourVector);
    unsigned count = points->size() / 3;
    unsigned indexCount = 0;
    unsigned short *indices = 0;
    ECBase::ECDynArray<unsigned> *values;
    if (!colours)
    {
        values = new ECBase::ECDynArray<unsigned>(0);
        values->resize(count);
        for (unsigned i = 0; i < count; ++i)
        {
            int a = DAO_FloatToInt(255.0f), r = DAO_FloatToInt(255.0f), g = DAO_FloatToInt(255.0f),
                b = DAO_FloatToInt(255.0f);
            (*values)[i] = (((((unsigned(a) << 8) | (r & 255)) << 8) | (g & 255)) << 8) | (b & 255);
        }
    }
    else
        values = colours;
    if (primitiveType == 5)
    {
        indexCount = count + 1;
        indices = new unsigned short[indexCount];
        for (unsigned short i = 0; i < count; ++i)
            indices[i] = i;
        indices[count] = 0;
    }
    else if (primitiveType != 6)
    {
        indexCount = count;
        indices = new unsigned short[indexCount];
        for (unsigned short i = 0; i < count; ++i)
            indices[i] = i;
    }
    int topology = s_primitiveTopologies[primitiveType];
    Multithreading::SynchSafePointer<ObjectBlueprint> blueprint(0);
    unsigned *colorData = PrimitiveData(values);
    float *pointData = PrimitiveData(points);
    blueprint = (BuildPrimitiveBlueprint(
        topology, (Vec3 *)pointData, (float *)colorData, count, indices, indexCount));
    if (physics)
    {
        Physics::MeshShapePrototype *mesh = new Physics::MeshShapePrototype;
        mesh->unkF0 |= 2;
        mesh->unkEC = 2;
        mesh->unkE0 = count;
        mesh->unkE4 = indexCount / 3;
        mesh->unkE8 = 12;
        mesh->unkF4 = PrimitiveData(points);
        mesh->unkF8 = indices;
        mesh->SetMesh(new Physics::MemoryStream);
        Physics::PhysicsManager *manager = Physics::PhysicsManager::Get();
        manager->CookTriangleMesh(mesh, mesh->GetMesh());
        blueprint.Get()->node->body = new Physics::RigidBodyPrototype;
        ((Eclipse::IGraphicsInternal *)blueprint.Get()->node->body)
            ->RegisterObject(reinterpret_cast<unsigned int>(mesh));
        {
            Physics::RigidBodyPrototype *body = blueprint.Get()->node->body;
            body->unk50 = 2;
        }
        {
            Physics::RigidBodyPrototype *body = blueprint.Get()->node->body;
            body->unk54 = false;
        }
        {
            Physics::RigidBodyPrototype *body = blueprint.Get()->node->body;
            body->unk54 = false;
        }
        blueprint.Get()->node->body->SetName(L"TriangleMeshPrimitive");
    }
    delete[] indices;
    if (colours != values)
        delete values;
    void *inst = blueprint.Get()->Instantiate(
        "Primitive", -1, -1, 0,
        ECBase::ECDynArray<Multithreading::SynchSafePointer<Graphics::MaterialState>>(0));
    SetColor(inst ? (char *)inst + 8 : 0, g_primitiveColor);
    SetScreenSpace(inst ? (char *)inst + 8 : 0, g_primitiveMaterialText);
    SetPointSize(inst ? (char *)inst + 8 : 0, s_primitivePointSize);
    SetPrimitiveMaterial(inst ? (char *)inst + 8 : 0, g_primitiveMaterialW, g_primitiveMaterialNoD);
    return inst ? (char *)inst + 8 : 0;
}
