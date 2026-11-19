namespace Physics {
class PhysicsControllerCapsule {
public:
    void GetMemoryFootprint(unsigned int* size, unsigned int* extra);
};
}

// FUNCTION: 0x00837CC0
void Physics::PhysicsControllerCapsule::GetMemoryFootprint(unsigned int* size, unsigned int* extra)
{
    *size = 0;
    *extra = 0;
    *size += 0x14;
}
