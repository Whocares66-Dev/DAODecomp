#include <new>
#include "Graphics/IMemoryFootprint.h" // verified class header (tools/adopt.py)

namespace Graphics
{
}

namespace Physics
{
class C_LibraryPhysicsMaterials : public Graphics::IMemoryFootprint
{
  public:
    C_LibraryPhysicsMaterials();
    virtual void CreateJoint() = 0;
    virtual void Clone() = 0;
    virtual ~C_LibraryPhysicsMaterials();
    C_LibraryPhysicsMaterials *ScalarDeletingDtor(unsigned flags);
};
} // namespace Physics

namespace Graphics
{
}

namespace Physics
{
class C_Scene : public Graphics::IMemoryFootprint
{
  public:
    C_Scene();
    virtual void CreateJoint() = 0;
    virtual void Clone() = 0;
    virtual ~C_Scene();
    C_Scene *ScalarDeletingDtor(unsigned flags);
};
} // namespace Physics

namespace Graphics
{
}

namespace Physics
{
class C_PhysicsModel : public Graphics::IMemoryFootprint
{
  public:
    C_PhysicsModel();
    virtual void CreateJoint() = 0;
    virtual void Clone() = 0;
    virtual ~C_PhysicsModel();
    C_PhysicsModel *ScalarDeletingDtor(unsigned flags);
};
} // namespace Physics

struct Vec3
{
    float x, y, z;
};
class Px8D0Owner
{
  public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual int v3();
    char pad4[0x10];
    int unk14;
    void Get(Vec3 *, unsigned);
};
namespace NXU
{
class C_TriangleMesh
{
  public:
    void addTri(Vec3 *, Vec3 *, Vec3 *);
};
} // namespace NXU
struct Px8D0Data
{
    char pad0[0x14];
    unsigned unk14;
    char *unk18;
    char *unk1C;
    char pad20[8];
    unsigned unk28;
    int unk2C;
    int unk30;
};
struct Px8D0Input
{
    char pad0[0x18];
    Px8D0Data *unk18;
    Px8D0Owner *unk1C;
};
// Adds a triangle from three indexed vertices when the input format is
// compatible.

// From src/ThirdParty_PhysX/0x008D00B0_FUN_008D00B0.cpp
// FUNCTION: 0x008D00B0
Physics::C_LibraryPhysicsMaterials *Physics::C_LibraryPhysicsMaterials::ScalarDeletingDtor(unsigned flags)
{
    this->C_LibraryPhysicsMaterials::~C_LibraryPhysicsMaterials();
    if (flags & 1)
        ::operator delete(this);
    return this;
}

// From src/ThirdParty_PhysX/0x008D0200_FUN_008D0200.cpp
// FUNCTION: 0x008D0200
Physics::C_Scene *Physics::C_Scene::ScalarDeletingDtor(unsigned flags)
{
    this->C_Scene::~C_Scene();
    if (flags & 1)
        ::operator delete(this);
    return this;
}

// From src/ThirdParty_PhysX/0x008D0920_FUN_008D0920.cpp
// FUNCTION: 0x008D0920
Physics::C_PhysicsModel *Physics::C_PhysicsModel::ScalarDeletingDtor(unsigned flags)
{
    this->C_PhysicsModel::~C_PhysicsModel();
    if (flags & 1)
        ::operator delete(this);
    return this;
}

// From src/ThirdParty_PhysX/0x008D0FB0_FUN_008D0FB0.cpp
// FUNCTION: 0x008D0FB0
void __stdcall FUN_008D0FB0(unsigned a, unsigned b, unsigned c, NXU::C_TriangleMesh *mesh, Px8D0Input *input)
{
    Px8D0Data *data = input->unk18;
    Px8D0Owner *vertices = input->unk1C;
    if (vertices && vertices->v3() == 2 && data && ((data->unk1C - data->unk18) & ~3) == 12 && data->unk30 == 3)
    {
        unsigned count = data->unk14;
        unsigned offset = data->unk28;
        a += offset;
        b += offset;
        c += offset;
        if (a < count && b < count && c < count && vertices->unk14 / 3 == count)
        {
            Vec3 v1, v2, v3;
            vertices->Get(&v1, a);
            vertices->Get(&v2, b);
            vertices->Get(&v3, c);
            mesh->addTri(&v1, &v2, &v3);
        }
    }
}
