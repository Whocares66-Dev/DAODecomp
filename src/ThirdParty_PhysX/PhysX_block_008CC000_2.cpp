#include <new>
#include "Graphics/IMemoryFootprint.h" // verified class header (tools/adopt.py)

namespace Graphics
{
}

namespace Physics
{
class C_PhysicsScene : public Graphics::IMemoryFootprint
{
  public:
    C_PhysicsScene();
    virtual void CreateJoint() = 0;
    virtual void Clone() = 0;
    virtual ~C_PhysicsScene();
    C_PhysicsScene *ScalarDeletingDtor(unsigned flags);
};
} // namespace Physics

namespace Graphics
{
}

namespace Physics
{
class C_LibraryPhysicsScenes : public Graphics::IMemoryFootprint
{
  public:
    C_LibraryPhysicsScenes();
    virtual void CreateJoint() = 0;
    virtual void Clone() = 0;
    virtual ~C_LibraryPhysicsScenes();
    C_LibraryPhysicsScenes *ScalarDeletingDtor(unsigned flags);
};
} // namespace Physics

namespace Graphics
{
}

namespace Physics
{
class C_LibraryGeometries : public Graphics::IMemoryFootprint
{
  public:
    C_LibraryGeometries();
    virtual void CreateJoint() = 0;
    virtual void Clone() = 0;
    virtual ~C_LibraryGeometries();
    C_LibraryGeometries *ScalarDeletingDtor(unsigned flags);
};
} // namespace Physics

namespace Graphics
{
}

namespace Physics
{
class C_VisualScene : public Graphics::IMemoryFootprint
{
  public:
    C_VisualScene();
    virtual void CreateJoint() = 0;
    virtual void Clone() = 0;
    virtual ~C_VisualScene();
    C_VisualScene *ScalarDeletingDtor(unsigned flags);
};
} // namespace Physics

namespace Graphics
{
}

namespace Physics
{
class C_LibraryVisualScenes : public Graphics::IMemoryFootprint
{
  public:
    C_LibraryVisualScenes();
    virtual void CreateJoint() = 0;
    virtual void Clone() = 0;
    virtual ~C_LibraryVisualScenes();
    C_LibraryVisualScenes *ScalarDeletingDtor(unsigned flags);
};
} // namespace Physics

// From src/ThirdParty_PhysX/0x008CFB80_FUN_008CFB80.cpp
// FUNCTION: 0x008CFB80
Physics::C_PhysicsScene *Physics::C_PhysicsScene::ScalarDeletingDtor(unsigned flags)
{
    this->C_PhysicsScene::~C_PhysicsScene();
    if (flags & 1)
        ::operator delete(this);
    return this;
}

// From src/ThirdParty_PhysX/0x008CFC90_FUN_008CFC90.cpp
// FUNCTION: 0x008CFC90
Physics::C_LibraryPhysicsScenes *Physics::C_LibraryPhysicsScenes::ScalarDeletingDtor(unsigned flags)
{
    this->C_LibraryPhysicsScenes::~C_LibraryPhysicsScenes();
    if (flags & 1)
        ::operator delete(this);
    return this;
}

// From src/ThirdParty_PhysX/0x008CFD90_FUN_008CFD90.cpp
// FUNCTION: 0x008CFD90
Physics::C_LibraryGeometries *Physics::C_LibraryGeometries::ScalarDeletingDtor(unsigned flags)
{
    this->C_LibraryGeometries::~C_LibraryGeometries();
    if (flags & 1)
        ::operator delete(this);
    return this;
}

// From src/ThirdParty_PhysX/0x008CFE90_FUN_008CFE90.cpp
// FUNCTION: 0x008CFE90
Physics::C_VisualScene *Physics::C_VisualScene::ScalarDeletingDtor(unsigned flags)
{
    this->C_VisualScene::~C_VisualScene();
    if (flags & 1)
        ::operator delete(this);
    return this;
}

// From src/ThirdParty_PhysX/0x008CFFA0_FUN_008CFFA0.cpp
// FUNCTION: 0x008CFFA0
Physics::C_LibraryVisualScenes *Physics::C_LibraryVisualScenes::ScalarDeletingDtor(unsigned flags)
{
    this->C_LibraryVisualScenes::~C_LibraryVisualScenes();
    if (flags & 1)
        ::operator delete(this);
    return this;
}
