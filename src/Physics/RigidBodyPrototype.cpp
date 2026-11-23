#include "../../include/Physics/RigidBodyPrototype.h"
#include "Physics/ShapePrototype.h"
template<> void std::vector<Physics::RigidBodyPrototype*>::resize(unsigned);
template<> __declspec(noalias) void std::vector<Physics::RigidBodyPrototype*>::push_back(Physics::RigidBodyPrototype* const&);

inline Graphics::IMemoryFootprint::~IMemoryFootprint() {}


void operator delete(void* p);

// From src/Physics/0x0081B2D0_Physics_RigidBodyPrototype_SetName.cpp
// FUNCTION: 0x0081B2D0
void Physics::RigidBodyPrototype::SetName(const std::wstring& n)
{
    name = n;
}

// From src/Physics/0x0081BE20_Physics_RigidBodyPrototype_GetMemoryFootprint.cpp
// FUNCTION: 0x0081BE20
void Physics::RigidBodyPrototype::GetMemoryFootprint(int* sizeOut, int* extraOut)
{
    int partSize, partExtra;
    *sizeOut = 0;
    *extraOut = 0;
    *sizeOut += sizeof(*this);

    int count0 = v4.size();
    for (int i = 0; i < count0; ++i) {
        v4[i]->GetMemoryFootprint(&partSize, &partExtra);
        *sizeOut += partSize;
        *extraOut += partExtra;
    }

    int count1 = v14.size();
    for (int i = 0; i < count1; ++i) {
        v14[i]->GetMemoryFootprint(&partSize, &partExtra);
        *sizeOut += partSize;
        *extraOut += partExtra;
    }

    int count2 = v24.size();
    for (int i = 0; i < count2; ++i) {
        v24[i]->Footprint()->GetMemoryFootprint(&partSize, &partExtra);
        *sizeOut += partSize;
        *extraOut += partExtra;
    }
}

// From src/Physics/0x0081BFA0_Physics_RigidBodyPrototype_RigidBodyPrototype.cpp
// FUNCTION: 0x0081BFA0
Physics::RigidBodyPrototype::RigidBodyPrototype()
{
}

// From src/Physics/0x0081C080_Physics_RigidBodyPrototype_RigidBodyPrototype.cpp
// FUNCTION: 0x0081C080
Physics::RigidBodyPrototype::~RigidBodyPrototype()
{
    ((ECBase::ECDynArray<Physics::LinkedObjectPrototype*>*)&v24)->DeleteAll(false);
    ((ECBase::ECDynArray<Physics::JointPrototype*>*)&v14)->DeleteAll(false);
    ((ECBase::ECDynArray<Physics::ShapePrototype*>*)&v4)->DeleteAll(false);
}

// From src/Physics/0x0081C120_Physics_RigidBodyPrototype_AddJoint.cpp
// FUNCTION: 0x0081C120
void Physics::RigidBodyPrototype::AddJoint(unsigned int joint)
{
    ((RigidBodyStorage::vector<unsigned int>&)v14).push_back(joint);
}

// From src/Physics/0x0081C300_Physics_RigidBodyPrototype_SplitByShape.cpp
// FUNCTION: 0x0081C300
bool Physics::RigidBodyPrototype::SplitByShape(std::vector<RigidBodyPrototype*>& outVector) {
    outVector.resize(0);
    if (v14.size()) return false;
    if (v24.size()) return false;
    if (v4.size() < 2) return false;
    for (unsigned i=0; i<v4.size(); ++i) {
        RigidBodyPrototype* obj = new RigidBodyPrototype;
        ShapePrototype* shape = v4[i]->Clone();
        obj->v4.push_back(shape);
        obj->tail.i50=tail.i50;
        obj->tail.b54=tail.b54;
        obj->tail.f58=tail.f58;
        obj->tail.f5C=tail.f5C;
        obj->tail.i60=tail.i60;
        obj->SetName(name);
        outVector.push_back(obj);
    }
    return true;
}

// From src/Physics/0x0081C450_Physics_RigidBodyPrototype_RigidBodyPrototype.cpp
// FUNCTION: 0x0081C450
Physics::RigidBodyPrototype* Physics::RigidBodyPrototype::ScalarDelete(unsigned char flags)
{
    this->RigidBodyPrototype::~RigidBodyPrototype();
    if (flags & 1)
        operator delete(this);
    return this;
}


