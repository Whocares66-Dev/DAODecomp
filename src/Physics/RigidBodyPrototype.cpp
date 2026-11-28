#include "Physics/RigidBodyPrototype.h"
#include "Physics/ShapePrototype.h"
#include "Physics/JointPrototype.h"
template <>
__declspec(noalias) void std::vector<Physics::ShapePrototype *>::push_back(Physics::ShapePrototype *const &);
template <>
__declspec(noalias) void std::vector<Physics::JointPrototype *>::push_back(Physics::JointPrototype *const &);
template <> void std::vector<Physics::RigidBodyPrototype *>::resize(unsigned);
template <>
__declspec(noalias) void std::vector<Physics::RigidBodyPrototype *>::push_back(Physics::RigidBodyPrototype *const &);

// From src/Physics/0x0081B2D0_Physics_RigidBodyPrototype_SetName.cpp
// FUNCTION: 0x0081B2D0
void Physics::RigidBodyPrototype::SetName(const ECBase::ECString &n)
{
    name = n;
}

// From src/Physics/0x0081BE20_Physics_RigidBodyPrototype_GetMemoryFootprint.cpp
// FUNCTION: 0x0081BE20
void Physics::RigidBodyPrototype::GetMemoryFootprint(int *sizeOut, int *extraOut)
{
    int partSize, partExtra;
    *sizeOut = 0;
    *extraOut = 0;
    *sizeOut += sizeof(*this);

    int count0 = shapes.size();
    for (int i = 0; i < count0; ++i)
    {
        shapes[i]->GetMemoryFootprint(&partSize, &partExtra);
        *sizeOut += partSize;
        *extraOut += partExtra;
    }

    int count1 = joints.size();
    for (int i = 0; i < count1; ++i)
    {
        joints[i]->GetMemoryFootprint(&partSize, &partExtra);
        *sizeOut += partSize;
        *extraOut += partExtra;
    }

    int count2 = linked.size();
    for (int i = 0; i < count2; ++i)
    {
        linked[i]->Footprint()->GetMemoryFootprint(&partSize, &partExtra);
        *sizeOut += partSize;
        *extraOut += partExtra;
    }
}

// From src/Physics/0x0081BFA0_Physics_RigidBodyPrototype_RigidBodyPrototype.cpp
// FUNCTION: 0x0081BFA0
Physics::RigidBodyPrototype::RigidBodyPrototype()
    : position(Vector3::Zero()), bodyType(-1), collisionResponseEnabled(true), density(10.0f), volume(0.0f),
      collisionGroup(0)
{
}

// From src/Physics/0x0081C080_Physics_RigidBodyPrototype_RigidBodyPrototype.cpp
// FUNCTION: 0x0081C080
Physics::RigidBodyPrototype::~RigidBodyPrototype()
{
    linked.DeleteAll(false);
    joints.DeleteAll(false);
    shapes.DeleteAll(false);
}

// From src/Physics/0x0081C120_Physics_RigidBodyPrototype_AddJoint.cpp
// FUNCTION: 0x0081C120
void Physics::RigidBodyPrototype::AddJoint(JointPrototype *joint)
{
    joints.push_back(joint);
}

// From src/Physics/0x0081C300_Physics_RigidBodyPrototype_SplitByShape.cpp
// FUNCTION: 0x0081C300
bool Physics::RigidBodyPrototype::SplitByShape(std::vector<RigidBodyPrototype *> &outVector)
{
    outVector.resize(0);
    if (joints.size())
        return false;
    if (linked.size())
        return false;
    if (shapes.size() < 2)
        return false;
    for (unsigned i = 0; i < shapes.size(); ++i)
    {
        RigidBodyPrototype *obj = new RigidBodyPrototype;
        obj->shapes.push_back(shapes[i]->Clone());
        obj->bodyType = bodyType;
        obj->collisionResponseEnabled = collisionResponseEnabled;
        obj->density = density;
        obj->volume = volume;
        obj->collisionGroup = collisionGroup;
        obj->SetName(name);
        outVector.push_back(obj);
    }
    return true;
}

// The compiler's scalar deleting destructor, emitted with the vftable in this
// file.
// FUNCTION: 0x0081C450 Physics::RigidBodyPrototype::`scalar deleting destructor'
