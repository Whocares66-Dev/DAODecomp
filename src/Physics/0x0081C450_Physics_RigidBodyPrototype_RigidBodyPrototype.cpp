namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint();
    virtual void GetMemoryFootprint(unsigned int* a, unsigned int* b) = 0;
};
}

void operator delete(void* p);

namespace Physics {
class RigidBodyPrototype : public Graphics::IMemoryFootprint {
public:
    int pad0[0x14 / 4];
    virtual ~RigidBodyPrototype();
    virtual void GetMemoryFootprint(unsigned int* sizeOut, unsigned int* extraOut);
    RigidBodyPrototype* ScalarDelete(unsigned char flags);
};
}

// FUNCTION: 0x0081C450
Physics::RigidBodyPrototype* Physics::RigidBodyPrototype::ScalarDelete(unsigned char flags)
{
    this->RigidBodyPrototype::~RigidBodyPrototype();
    if (flags & 1)
        operator delete(this);
    return this;
}
