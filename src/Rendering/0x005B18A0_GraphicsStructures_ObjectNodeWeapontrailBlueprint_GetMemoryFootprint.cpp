// Candidate for 0x005B18A0 GraphicsStructures::ObjectNodeWeapontrailBlueprint::GetMemoryFootprint.

namespace GraphicsStructures {

class ObjectNodeBlueprint {
public:
    void GetMemoryFootprint(unsigned int* size, unsigned int* shared);
};

class ObjectNodeWeapontrailBlueprint : public ObjectNodeBlueprint {
public:
    void GetMemoryFootprint(unsigned int* size, unsigned int* shared);
    int pad0[0x14c / 4];
    int unk14C;
    int pad1[(0x168 - 0x150) / 4];
    int unk168;
};

}

// FUNCTION: 0x005B18A0
void GraphicsStructures::ObjectNodeWeapontrailBlueprint::GetMemoryFootprint(unsigned int* size, unsigned int* shared)
{
    unsigned int a;
    unsigned int b;
    *size = 0;
    *shared = 0;
    *size = *size + 0x180;
    unsigned int uVar1 = *size + unk14C * 2;
    *size = uVar1;
    *size = uVar1 + unk168 * 2;
    ObjectNodeBlueprint::GetMemoryFootprint(&a, &b);
    *size = *size + a;
    *shared = *shared + b;
}
