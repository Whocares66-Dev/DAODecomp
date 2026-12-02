#include <new>
#include "Graphics/IMemoryFootprint.h" // verified class header (tools/adopt.py)
#include <string.h>
#include <intrin.h>

namespace Graphics
{
}

namespace Physics
{
class C_IntArray : public Graphics::IMemoryFootprint
{
  public:
    C_IntArray();
    virtual void CreateJoint() = 0;
    virtual void Clone() = 0;
    virtual ~C_IntArray();
    C_IntArray *ScalarDeletingDtor(unsigned flags);
};
} // namespace Physics

struct Vec3
{
    float x, y, z;
};

class Px8CCOwner
{
  public:
    int pad14[5];
    int count;
    int pad1c[2];
    float *values;
    void Get(Vec3 *out, unsigned index);
};

// Returns the indexed three-float value, or zeroes when out of range.

namespace Graphics
{
}

namespace Physics
{
class C_FloatArray : public Graphics::IMemoryFootprint
{
  public:
    C_FloatArray();
    virtual void CreateJoint() = 0;
    virtual void Clone() = 0;
    virtual ~C_FloatArray();
    C_FloatArray *ScalarDeletingDtor(unsigned flags);
};
} // namespace Physics

struct Px8CCEntry
{
    int unk0;
    const char *unk4;
};
struct Px8CCContext
{
    char pad0[0x18];
    Px8CCEntry **unk18;
    Px8CCEntry **unk1C;
    Px8CCEntry *FUN_008CE7E0(const char *name);
};
// Searches entries for a matching name, ignoring an optional leading hash.

namespace Graphics
{
}

namespace Physics
{
class C_Accessor : public Graphics::IMemoryFootprint
{
  public:
    C_Accessor();
    virtual void CreateJoint() = 0;
    virtual void Clone() = 0;
    virtual ~C_Accessor();
    C_Accessor *ScalarDeletingDtor(unsigned flags);
};
} // namespace Physics

namespace Graphics
{
}

namespace Physics
{
class C_Vertices : public Graphics::IMemoryFootprint
{
  public:
    C_Vertices();
    virtual void CreateJoint() = 0;
    virtual void Clone() = 0;
    virtual ~C_Vertices();
    C_Vertices *ScalarDeletingDtor(unsigned flags);
};
} // namespace Physics

namespace Graphics
{
}

namespace Physics
{
class C_Triangles : public Graphics::IMemoryFootprint
{
  public:
    C_Triangles();
    virtual void CreateJoint() = 0;
    virtual void Clone() = 0;
    virtual ~C_Triangles();
    C_Triangles *ScalarDeletingDtor(unsigned flags);
};
} // namespace Physics

namespace Graphics
{
}

namespace Physics
{
class C_Mesh : public Graphics::IMemoryFootprint
{
  public:
    C_Mesh();
    virtual void CreateJoint() = 0;
    virtual void Clone() = 0;
    virtual ~C_Mesh();
    C_Mesh *ScalarDeletingDtor(unsigned flags);
};
} // namespace Physics

namespace Graphics
{
}

namespace Physics
{
class C_Geometry : public Graphics::IMemoryFootprint
{
  public:
    C_Geometry();
    virtual void CreateJoint() = 0;
    virtual void Clone() = 0;
    virtual ~C_Geometry();
    C_Geometry *ScalarDeletingDtor(unsigned flags);
};
} // namespace Physics

namespace Graphics
{
}

namespace Physics
{
class C_RigidBody : public Graphics::IMemoryFootprint
{
  public:
    C_RigidBody();
    virtual void CreateJoint() = 0;
    virtual void Clone() = 0;
    virtual ~C_RigidBody();
    C_RigidBody *ScalarDeletingDtor(unsigned flags);
};
} // namespace Physics

namespace Graphics
{
}

namespace Physics
{
class C_LibraryPhysicsModels : public Graphics::IMemoryFootprint
{
  public:
    C_LibraryPhysicsModels();
    virtual void CreateJoint() = 0;
    virtual void Clone() = 0;
    virtual ~C_LibraryPhysicsModels();
    C_LibraryPhysicsModels *ScalarDeletingDtor(unsigned flags);
};
} // namespace Physics

namespace Graphics
{
}

namespace Physics
{
class C_InstancePhysicsModel : public Graphics::IMemoryFootprint
{
  public:
    C_InstancePhysicsModel();
    virtual void CreateJoint() = 0;
    virtual void Clone() = 0;
    virtual ~C_InstancePhysicsModel();
    C_InstancePhysicsModel *ScalarDeletingDtor(unsigned flags);
};
} // namespace Physics

// From src/ThirdParty_PhysX/0x008CC630_FUN_008CC630.cpp
// FUNCTION: 0x008CC630
Physics::C_IntArray *Physics::C_IntArray::ScalarDeletingDtor(unsigned flags)
{
    this->C_IntArray::~C_IntArray();
    if (flags & 1)
        ::operator delete(this);
    return this;
}

// From src/ThirdParty_PhysX/0x008CC760_FUN_008CC760.cpp
// FUNCTION: 0x008CC760
void Px8CCOwner::Get(Vec3 *out, unsigned index)
{
    out->x = 0.0f;
    out->y = 0.0f;
    out->z = 0.0f;
    if (index < (unsigned)(count / 3))
    {
        out->x = values[index * 3];
        out->y = values[index * 3 + 1];
        out->z = values[index * 3 + 2];
    }
}

// From src/ThirdParty_PhysX/0x008CC7C0_FUN_008CC7C0.cpp
// FUNCTION: 0x008CC7C0
Physics::C_FloatArray *Physics::C_FloatArray::ScalarDeletingDtor(unsigned flags)
{
    this->C_FloatArray::~C_FloatArray();
    if (flags & 1)
        ::operator delete(this);
    return this;
}

// From src/ThirdParty_PhysX/0x008CE7E0_FUN_008CE7E0.cpp
// FUNCTION: 0x008CE7E0
Px8CCEntry *Px8CCContext::FUN_008CE7E0(const char *name)
{
    Px8CCEntry *result = 0;
    unsigned i = 0;
    if (i < (unsigned)(unk1C - unk18))
    {
        Px8CCEntry **p = (Px8CCEntry * *volatile &)unk18;
        do
        {
            const char *s = name;
            Px8CCEntry *entry = *p;
            if (s && entry->unk4)
            {
                if (*s == '#')
                    ++s;
                if (strcmp(s, entry->unk4) == 0)
                {
                    result = entry;
                    break;
                }
            }
            _ReadWriteBarrier();
            ++i;
            ++p;
        } while (i < (unsigned)(unk1C - unk18));
    }
    return result;
}

// From src/ThirdParty_PhysX/0x008CED40_FUN_008CED40.cpp
// FUNCTION: 0x008CED40
Physics::C_Accessor *Physics::C_Accessor::ScalarDeletingDtor(unsigned flags)
{
    this->C_Accessor::~C_Accessor();
    if (flags & 1)
        ::operator delete(this);
    return this;
}

// From src/ThirdParty_PhysX/0x008CEE50_FUN_008CEE50.cpp
// FUNCTION: 0x008CEE50
Physics::C_Vertices *Physics::C_Vertices::ScalarDeletingDtor(unsigned flags)
{
    this->C_Vertices::~C_Vertices();
    if (flags & 1)
        ::operator delete(this);
    return this;
}

// From src/ThirdParty_PhysX/0x008CEFD0_FUN_008CEFD0.cpp
// FUNCTION: 0x008CEFD0
Physics::C_Triangles *Physics::C_Triangles::ScalarDeletingDtor(unsigned flags)
{
    this->C_Triangles::~C_Triangles();
    if (flags & 1)
        ::operator delete(this);
    return this;
}

// From src/ThirdParty_PhysX/0x008CF180_FUN_008CF180.cpp
// FUNCTION: 0x008CF180
Physics::C_Mesh *Physics::C_Mesh::ScalarDeletingDtor(unsigned flags)
{
    this->C_Mesh::~C_Mesh();
    if (flags & 1)
        ::operator delete(this);
    return this;
}

// From src/ThirdParty_PhysX/0x008CF280_FUN_008CF280.cpp
// FUNCTION: 0x008CF280
Physics::C_Geometry *Physics::C_Geometry::ScalarDeletingDtor(unsigned flags)
{
    this->C_Geometry::~C_Geometry();
    if (flags & 1)
        ::operator delete(this);
    return this;
}

// From src/ThirdParty_PhysX/0x008CF710_FUN_008CF710.cpp
// FUNCTION: 0x008CF710
Physics::C_RigidBody *Physics::C_RigidBody::ScalarDeletingDtor(unsigned flags)
{
    this->C_RigidBody::~C_RigidBody();
    if (flags & 1)
        ::operator delete(this);
    return this;
}

// From src/ThirdParty_PhysX/0x008CF870_FUN_008CF870.cpp
// FUNCTION: 0x008CF870
Physics::C_LibraryPhysicsModels *Physics::C_LibraryPhysicsModels::ScalarDeletingDtor(unsigned flags)
{
    this->C_LibraryPhysicsModels::~C_LibraryPhysicsModels();
    if (flags & 1)
        ::operator delete(this);
    return this;
}

// From src/ThirdParty_PhysX/0x008CFA60_FUN_008CFA60.cpp
// FUNCTION: 0x008CFA60
Physics::C_InstancePhysicsModel *Physics::C_InstancePhysicsModel::ScalarDeletingDtor(unsigned flags)
{
    this->C_InstancePhysicsModel::~C_InstancePhysicsModel();
    if (flags & 1)
        ::operator delete(this);
    return this;
}
