// Candidate for 0x00597B00 Physics::ClothMeshPrototype::GetMemoryFootprint.

namespace Physics {
class ClothMeshPrototype {
public:
    void GetMemoryFootprint(unsigned int* size, unsigned int* extra);
};
}

// FUNCTION: 0x00597B00
void Physics::ClothMeshPrototype::GetMemoryFootprint(unsigned int* size, unsigned int* extra)
{
    *size = 0;
    *extra = 0;
    *size += 0x38;
}
