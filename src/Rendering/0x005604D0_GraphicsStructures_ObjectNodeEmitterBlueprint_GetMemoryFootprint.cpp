namespace GraphicsStructures {

class ObjectNodeBlueprint {
public:
    void GetMemoryFootprint(int* a, int* b);
};

class ObjectNodeEmitterBlueprint : public ObjectNodeBlueprint {
public:
    int pad0[0x148 / 4];
    int field148;
    int pad1[(0x164 - 0x14C) / 4];
    int field164;
    int pad2[(0x29C - 0x168) / 4];
    int field29C;

    void GetMemoryFootprint(unsigned int* sizeA, unsigned int* sizeB);
};

}

// FUNCTION: 0x005604D0
void GraphicsStructures::ObjectNodeEmitterBlueprint::GetMemoryFootprint(unsigned int* sizeA, unsigned int* sizeB)
{
    unsigned int* pa = sizeA;
    *pa = 0;
    unsigned int* pb = sizeB;
    *pb = 0;
    *pa = *pa + 0x310;
    *pa = *pa + field148 * 2;
    *pa = *pa + field164 * 2;
    *pa = *pa + field29C * 2;
    ObjectNodeBlueprint::GetMemoryFootprint((int*)&sizeA, (int*)&sizeB);
    *pa = *pa + (unsigned int)sizeA;
    *pb = *pb + (unsigned int)sizeB;
}
