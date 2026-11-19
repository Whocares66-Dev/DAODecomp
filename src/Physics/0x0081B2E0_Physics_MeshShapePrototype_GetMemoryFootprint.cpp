// Candidate for 0x0081B2E0 Physics::MeshShapePrototype::GetMemoryFootprint.

namespace Physics {
class MeshShapePrototype {
public:
    int pad0[0xe0 / 4];
    int unkE0;
    int unkE4;
    int unkE8;
    int unkEC;
    void GetMemoryFootprint(unsigned int* sizeOut, unsigned int* extraOut);
};
}

// FUNCTION: 0x0081B2E0
void Physics::MeshShapePrototype::GetMemoryFootprint(unsigned int* sizeOut, unsigned int* extraOut)
{
    *sizeOut = 0;
    *extraOut = 0;
    *sizeOut += 0x110;
    *sizeOut = unkE8 * unkE0 + *sizeOut;
    *sizeOut = *sizeOut + unkEC * unkE4 * 3;
}
